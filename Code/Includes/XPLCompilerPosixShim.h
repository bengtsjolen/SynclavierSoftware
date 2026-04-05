/* Minimal types for Linux/POSIX builds where SynclavierFileReference (Mac) is not used. */

#ifndef XPLCompilerPosixShim_h
#define XPLCompilerPosixShim_h

#include <stdint.h>

/*
 * When SynclavierFileReference.h is included first, it already defines SyncFSSpec and
 * declares SyncFSSpecRetain/Release (implemented in SynclavierFileReferencePosix.cpp).
 * Skip the shim so AbleDiskTool and other POSIX file-ref users do not get duplicate types.
 * The XPL compiler and SCSILib.cpp (Linux) include XPLRuntime without that header and use this.
 */
#ifndef __XPL_Compiler_XCode4_10_8__SynclavierFileReference__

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

#endif /* !SynclavierFileReference.h */

#endif /* XPLCompilerPosixShim_h */
