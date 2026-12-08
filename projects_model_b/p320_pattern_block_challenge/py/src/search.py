"""Predicate filtering, multi-key ordering, top-K limits, and hints."""
from lexer import LexError, need_enum, need_int, need_text
from domain import KIND_AREA, SORT_VALUES, first_empty

STATUS_VALUES = {"placed", "removed", "all"}

def parse_report(args):
    """Decode REPORT options, rejecting unknown enum values."""
    kind = need_text(args, "kind", "all")
    if kind != "all" and kind not in KIND_AREA:
        raise LexError("TYPE")
    status = need_enum(args, "status", STATUS_VALUES, "all")
    sort = need_enum(args, "sort", SORT_VALUES, "id")
    limit = need_int(args, "limit", 0)
    hint = need_int(args, "hint", 0)
    if limit < 0 or limit > 1000 or hint < 0 or hint > 1:
        raise LexError("BOUNDS")
    return kind, status, sort, limit, hint

def filter_blocks(state, kind, status):
    """Apply kind and lifecycle predicates to registry records."""
    rows = []
    for block in state.registry.all():
        if kind != "all" and block.kind != kind:
            continue
        if status != "all" and block.status != status:
            continue
        rows.append(block)
    return rows

def sort_blocks(blocks, mode):
    """Sort by the requested primary key with id as the final tie-breaker."""
    if mode == "area":
        return sorted(blocks, key=lambda b: (-b.area, b.block_id))
    if mode == "kind":
        return sorted(blocks, key=lambda b: (b.kind, b.block_id))
    if mode == "pos":
        return sorted(blocks, key=lambda b: (b.row, b.col, b.block_id))
    return sorted(blocks, key=lambda b: b.block_id)

def query(state, args):
    """Return the filtered, sorted, limited rows plus report options."""
    kind, status, mode, limit, hint = parse_report(args)
    rows = sort_blocks(filter_blocks(state, kind, status), mode)
    if limit > 0:
        rows = rows[:limit]
    empty = first_empty(state.rows, state.cols, state.registry.occupied())
    return rows, hint, empty
