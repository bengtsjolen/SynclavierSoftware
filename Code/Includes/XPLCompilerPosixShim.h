/* Minimal types for Linux/POSIX builds where SynclavierFileReference (Mac) is not used. */

#ifndef XPLCompilerPosixShim_h
#define XPLCompilerPosixShim_h

#include <stdint.h>

/* Match 64-bit Synclavier SyncFSSpec layout (packed union, 70 bytes) for scsi_device embedding. */
#pragma pack(push, 2)
typedef union SyncFSSpec {
    uint8_t hidden[70];
    struct {
        void *file_ref;
        char file_name[62];
    };
} SyncFSSpec;
#pragma pack(pop)

inline void SyncFSSpecRetain(SyncFSSpec *) {}
inline void SyncFSSpecRelease(SyncFSSpec *) {}

#endif
