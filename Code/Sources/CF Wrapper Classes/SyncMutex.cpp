//
//  SyncMutex.cpp
//  Synclavier³
//

#include "SyncMutex.h"

#ifdef __macos__
#include <dispatch/dispatch.h>
#endif

static const int SyncMutexInitSize = 30;

static SyncMutex *SyncMutexInitList[SyncMutexInitSize];
static int SyncMutexInitStuffed;
static bool SyncMutexInitInited;

SyncMutex::SyncMutex()
{
#ifdef __macos__
    mutex = NULL;
    owner = NULL;
#endif
    count = 0;

    if (SyncMutexInitInited)
        InitOne();

    else if (SyncMutexInitStuffed < SyncMutexInitSize)
        SyncMutexInitList[SyncMutexInitStuffed++] = this;

    else
        abort();
}

SyncMutex::~SyncMutex()
{
#ifdef __macos__
    if (mutex)
        dispatch_release(mutex);

    mutex = NULL;
    owner = NULL;
#endif
    count = 0;
}

long SyncMutex::Wait()
{
#ifdef __macos__
    return dispatch_semaphore_wait(mutex, DISPATCH_TIME_FOREVER);
#else
    mutex.lock();
    return 0;
#endif
}

long SyncMutex::Test()
{
#ifdef __macos__
    return dispatch_semaphore_wait(mutex, DISPATCH_TIME_NOW);
#else
    return mutex.try_lock() ? 0 : 1;
#endif
}

void SyncMutex::Signal()
{
#ifdef __macos__
    dispatch_semaphore_signal(mutex);
#else
    mutex.unlock();
#endif
}

void SyncMutex::InitOne()
{
#ifdef __macos__
    if (mutex == NULL)
        mutex = dispatch_semaphore_create(1);
#endif
}

void SyncMutex::InitAll()
{
    while (SyncMutexInitStuffed > 0)
        SyncMutexInitList[--SyncMutexInitStuffed]->InitOne();

    SyncMutexInitInited = true;
}

SyncMutexWaiter::SyncMutexWaiter(SyncMutex &inMutex) : mutex(inMutex)
{
#ifdef __macos__
    if (mutex.owner == dispatch_get_current_queue())
        mutex.count++;

    else {
        dispatch_semaphore_wait(mutex.mutex, DISPATCH_TIME_FOREVER);
        mutex.owner = dispatch_get_current_queue();
        mutex.count = 0;
    }
#else
    mutex.mutex.lock();
#endif
}

SyncMutexWaiter::~SyncMutexWaiter()
{
#ifdef __macos__
    if (mutex.count)
        mutex.count--;

    else {
        mutex.owner = NULL;
        dispatch_semaphore_signal(mutex.mutex);
    }
#else
    mutex.mutex.unlock();
#endif
}

SyncScrubber::SyncScrubber(SyncScrubberBlock block)
{
    scrubberBlock = block;
}

SyncScrubber::~SyncScrubber()
{
    scrubberBlock();
}
