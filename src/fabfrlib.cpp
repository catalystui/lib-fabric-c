#include "fabfrlib.hpp"

using namespace catalyst;

void fabfr_frame_init(FABFRLIB_FRAME* frame, FABFRLIB_ITEM* items, CATALYST_NUINT capacity) {
    frame->items = items;
    frame->capacity = capacity;
    frame->count = 0;
}

void fabfr_frame_reset(FABFRLIB_FRAME* frame) {
    frame->count = 0;
}

CATALYST_RESULT fabfr_frame_append(FABFRLIB_FRAME* frame, const FABFRLIB_ITEM* item) {
    if (frame->count == frame->capacity) return RESULT(STATUS_CODE_ERROR_BUFFER_OVERFLOW, 0x01, 0x01, 0);
    frame->items[frame->count] = *item;
    ++frame->count;
    return RESULT(STATUS_CODE_SUCCESS, 0x01, 0x02, 0);
}

CATALYST_RESULT fabfr_frame_visit(const FABFRLIB_FRAME* frame, FABFRLIB_VISITOR visitor, void* context) {
    if (frame->count == 0) return RESULT(STATUS_CODE_SUCCESS_NOOP, 0x02, 0x01, 0);
    for (NUINT index = 0; index < frame->count; ++index) {
        const CATALYST_RESULT result = visitor(context, frame->items + index);
        if (result.status == STATUS_CODE_ERROR_INVALID_ARGUMENT) return RESULT(STATUS_CODE_ERROR_DEPENDENCY_FAILURE, 0x02, 0x02, result.status);
        if (!status_code_is_success(result.status)) return RESULT(result.status, 0x02, 0x03, result.detail);
    }
    return RESULT(STATUS_CODE_SUCCESS, 0x02, 0x04, 0);
}
