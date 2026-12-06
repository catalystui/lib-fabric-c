#ifndef FABFRLIB_H
#define FABFRLIB_H
#include "catalyst.h"
#ifdef __cplusplus
extern "C" {
#endif

#if defined(_WIN32) || defined(__CYGWIN__)
    #if defined(FABFRLIB_EXPORTS)
        #define FABFRLIB_API __declspec(dllexport)
    #elif defined(FABFRLIB_USE_DLL)
        #define FABFRLIB_API __declspec(dllimport)
    #else
        #define FABFRLIB_API
    #endif
#else
    #define FABFRLIB_API
#endif

/** Describes one prepared element at its resolved bounds. */
typedef struct FABFRLIB_ITEM {
    CATALYST_NUINT x;
    CATALYST_NUINT y;
    CATALYST_NUINT width;
    CATALYST_NUINT height;
    const void* element;
} FABFRLIB_ITEM;

/** Stores a single pass of prepared elements in append order. */
typedef struct FABFRLIB_FRAME {
    FABFRLIB_ITEM* items;
    CATALYST_NUINT capacity;
    CATALYST_NUINT count;
} FABFRLIB_FRAME;

/** Consumes one read-only item from a prepared frame. */
typedef CATALYST_RESULT (*FABFRLIB_VISITOR)(void* context, const FABFRLIB_ITEM* item);

/** Bind writable storage and initialize an empty frame. */
FABFRLIB_API void fabfr_frame_init(FABFRLIB_FRAME* frame, FABFRLIB_ITEM* items, CATALYST_NUINT capacity);

/** Clear the prepared elements without changing their backing storage. */
FABFRLIB_API void fabfr_frame_reset(FABFRLIB_FRAME* frame);

/** Append a copy of the supplied item without reallocating. */
FABFRLIB_API CATALYST_RESULT fabfr_frame_append(FABFRLIB_FRAME* frame, const FABFRLIB_ITEM* item);

/** Visit prepared elements in append order until the pass completes or reports a warning or failure. */
FABFRLIB_API CATALYST_RESULT fabfr_frame_visit(const FABFRLIB_FRAME* frame, FABFRLIB_VISITOR visitor, void* context);

#ifdef __cplusplus
}
#endif
#endif
