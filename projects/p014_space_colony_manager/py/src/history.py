from store import MAX_HISTORY


def push_snapshot(stack, colony):
    if len(stack) >= MAX_HISTORY:
        stack.pop(0)
    stack.append(colony.clone())


def can_undo(stack):
    return len(stack) > 0


def restore_snapshot(stack):
    if not stack:
        return None
    return stack.pop()


def history_depth(stack):
    return len(stack)


def clear_history(stack):
    del stack[:]
    return 0


def undo_result(colony, stack):
    line = "UNDO turn={} structures={} depth={}".format(
        colony.turn, len(colony.structures), history_depth(stack)
    )
    return line


def summarize_history(stack):
    depth = history_depth(stack)
    if depth == 0:
        return "history=empty"
    return "history={} snapshots".format(depth)
