"""Mutation journal with deterministic replay-based rollback."""

try:
    from .mutations import apply_op
    from .store import MAX_OPS, reset_runtime
except ImportError:
    from mutations import apply_op
    from store import MAX_OPS, reset_runtime


def record(ops, op):
    if len(ops) >= MAX_OPS:
        return "LIMIT"
    ops.append(op)
    return None


def replay(state, ops):
    state.budget = state.base_budget
    reset_runtime(state)
    for op in ops:
        error = apply_op(state, op)
        if error is not None:
            return error
    return None


def undo(state, ops, count):
    if count <= 0 or count > len(ops):
        return "UNDO_RANGE"
    del ops[len(ops) - count:]
    return replay(state, ops)
