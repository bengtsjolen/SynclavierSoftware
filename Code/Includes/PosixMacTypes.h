/* Minimal Mac-style types and error codes for Linux userland tools (no Carbon/CoreServices). */

#pragma once

#include <stdint.h>

typedef int64_t SInt64;

typedef int16_t OSErr;
typedef int32_t SInt32;
typedef uint32_t UInt32;
typedef uint16_t UInt16;
typedef uint32_t OSType;

enum {
	noErr    = 0,
	fnfErr   = -43,
	eofErr   = -39,
	ioErr    = -36,
	readErr  = -19,
	writErr  = -20,
	memFullErr = -108,
	mFulErr    = -108,
	dskFulErr  = -34,
	opWrErr    = -49,
	permErr    = -54,
};

/* Big-endian four-char type (matches traditional OSType layout). */
#define SYNC_FOUR_CHAR(a, b, c, d) \
	((uint32_t)(uint8_t)(a) << 24 | (uint32_t)(uint8_t)(b) << 16 | (uint32_t)(uint8_t)(c) << 8 | (uint32_t)(uint8_t)(d))

#if __BYTE_ORDER__ == __ORDER_LITTLE_ENDIAN__
#define sync_swap16_big_to_host(x) __builtin_bswap16((uint16_t)(x))
#define sync_swap32_big_to_host(x) __builtin_bswap32((uint32_t)(x))
#else
#define sync_swap16_big_to_host(x) ((uint16_t)(x))
#define sync_swap32_big_to_host(x) ((uint32_t)(x))
#endif

#define CFSwapInt32BigToHost(x) sync_swap32_big_to_host(x)

/* Match Carbon fork positionMode bits used by MacFileSim / XPL runtime. */
#ifndef fsFromStart
#define fsFromStart 1u
#endif
