#ifndef FABFRLIB_HPP
#define FABFRLIB_HPP
#include "catalyst.hpp"
#include "fabfrlib.h"

namespace catalyst {

/** Describes one prepared element at its resolved bounds. */
typedef ::FABFRLIB_ITEM FRAME_ITEM;

/** Stores a single pass of prepared elements in append order. */
typedef ::FABFRLIB_FRAME COMPOSITION_FRAME;

/** Consumes one read-only item from a prepared frame. */
typedef ::FABFRLIB_VISITOR FRAME_VISITOR;

/** Bind writable storage and initialize an empty frame. */
inline void composition_frame_init(COMPOSITION_FRAME* frame, FRAME_ITEM* items, NUINT capacity) {
    ::fabfr_frame_init(frame, items, capacity);
}

/** Clear the prepared elements without changing their backing storage. */
inline void composition_frame_reset(COMPOSITION_FRAME* frame) {
    ::fabfr_frame_reset(frame);
}

/** Append a copy of the supplied item without reallocating. */
inline RESULT composition_frame_append(COMPOSITION_FRAME* frame, const FRAME_ITEM* item) {
    return ::fabfr_frame_append(frame, item);
}

/** Visit prepared elements in append order until the pass completes or reports a warning or failure. */
inline RESULT composition_frame_visit(const COMPOSITION_FRAME* frame, FRAME_VISITOR visitor, void* context) {
    return ::fabfr_frame_visit(frame, visitor, context);
}

}
#endif
