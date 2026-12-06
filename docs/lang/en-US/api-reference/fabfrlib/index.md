# FABFRLIB API Reference

**Header (C):** `fabfrlib.h`\
**Header (C++):** `fabfrlib.hpp`\
**Namespace (C++):** `catalyst`\
**Library:** `fabfr`\
**Dependencies:** [CATALYST](https://github.com/catalystui/lib-core-c)

## Usage Notes

A frame represents prepared visual state for one pass. Append in the intended back-to-front order, then visit from first to last. Fabric does not perform layout, issue rendering commands, allocate, or dispatch work across threads. The caller retains the frame, backing array, and element payloads and synchronizes shared access. Initialize or reset the frame instead of changing its fields directly.

## Summary

- **Macros:** [`FABFRLIB_API`](#fabfrlib_api)
- **Types:** [`FABFRLIB_ITEM`](#fabfrlib_item), [`FABFRLIB_FRAME`](#fabfrlib_frame), [`FABFRLIB_VISITOR`](#fabfrlib_visitor)
- **Functions:** [`fabfr_frame_init`](#fabfr_frame_init), [`fabfr_frame_reset`](#fabfr_frame_reset), [`fabfr_frame_append`](#fabfr_frame_append), [`fabfr_frame_visit`](#fabfr_frame_visit)

## Macros

### FABFRLIB_API

Declares Win32 shared-library import or export. The build supplies the appropriate definitions for shared linkage; static consumers leave them unset.

## Types

### FABFRLIB_ITEM

One prepared visual item, after layout. The item does not define rendering or input behavior.

**Fields:**\
`x`, `y`: Resolved unsigned horizontal and vertical offsets.\
`width`, `height`: Resolved extents; zero is allowed.\
`element`: Optional caller-owned payload, never dereferenced by Fabric.

```c
typedef struct FABFRLIB_ITEM {
    CATALYST_NUINT x;
    CATALYST_NUINT y;
    CATALYST_NUINT width;
    CATALYST_NUINT height;
    const void* element;
} FABFRLIB_ITEM;
```

**C++:** `FRAME_ITEM`.

### FABFRLIB_FRAME

The current prepared pass and its caller-provided storage.

**Fields:**\
`items`: Writable caller-owned array of the actual C item type in both languages. May be null only at zero capacity.\
`capacity`: Total number of item slots.\
`count`: Number of prepared items in append order.

```c
typedef struct FABFRLIB_FRAME {
    FABFRLIB_ITEM* items;
    CATALYST_NUINT capacity;
    CATALYST_NUINT count;
} FABFRLIB_FRAME;
```

**C++:** `COMPOSITION_FRAME`.

### FABFRLIB_VISITOR

The synchronous consumer of a frame item. It receives the original opaque context and the borrowed item. Do not retain the item pointer beyond the visit or mutate the frame or its array while traversal is active. Return a Core Result for that visit.

```c
typedef CATALYST_RESULT (*FABFRLIB_VISITOR)(void* context, const FABFRLIB_ITEM* item);
```

**C++:** `FRAME_VISITOR`.

## Functions

### fabfr_frame_init

```c
void fabfr_frame_init(FABFRLIB_FRAME* frame, FABFRLIB_ITEM* items, CATALYST_NUINT capacity);
```

Set up caller-owned storage for a new pass. No item storage is touched.

**Parameters:**\
`frame`: Writable object, separate from the item array.\
`items`: Writable array of at least `capacity` items, or null when capacity is zero.\
`capacity`: Accessible item count.

**C++:** `composition_frame_init`.

### fabfr_frame_reset

```c
void fabfr_frame_reset(FABFRLIB_FRAME* frame);
```

Set the frame count to zero without freeing, clearing, or changing the storage binding.

**Parameters:**\
`frame`: Writable initialized frame.

**C++:** `composition_frame_reset`.

### fabfr_frame_append

```c
CATALYST_RESULT fabfr_frame_append(FABFRLIB_FRAME* frame, const FABFRLIB_ITEM* item);
```

Copy the item and its bounds into the next available slot. The payload remains borrowed. A full frame is left unchanged.

**Parameters:**\
`frame`: Writable initialized frame.\
`item`: Readable item. It may be a live item in the same frame.

**Context:** `0x01`\
**Results:**

| Result | Status | Operation | Detail |
| --- | --- | --- | --- |
| `0x90010100` | `ERROR_BUFFER_OVERFLOW` | Append to a full frame | — |
| `0x00010200` | `SUCCESS` | Append item to frame | — |

**C++:** `composition_frame_append`.

### fabfr_frame_visit

```c
CATALYST_RESULT fabfr_frame_visit(const FABFRLIB_FRAME* frame, FABFRLIB_VISITOR visitor, void* context);
```

Visit items in append order. Both success codes allow traversal to continue. A warning, error, or fatal Result stops the pass immediately; previously visited items are not undone.

**Parameters:**\
`frame`: Readable initialized frame.\
`visitor`: Non-null visitor, even if the frame is empty.\
`context`: Caller-provided pointer forwarded unchanged; may be null.

**Context:** `0x02`\
**Results:**

| Result | Status | Operation | Detail |
| --- | --- | --- | --- |
| `0x01020100` | `SUCCESS_NOOP` | Skip empty frame | — |
| `0x8A020281` | `ERROR_DEPENDENCY_FAILURE` | Visitor reports an argument error | Visitor's `ERROR_INVALID_ARGUMENT` code, not this function's argument index |
| `0xSS0203DD` | Visitor's warning, error, or fatal status | Stop after visitor report | Visitor's detail |
| `0x00020400` | `SUCCESS` | Complete all visits | — |

**C++:** `composition_frame_visit`.
