"""Undo ledger recording and inverse state replay."""

ERR_UNDO_EMPTY = "ERR UNDO_EMPTY"


def record_add(state, op, ident):
    """Remember that an entity was created so undo can remove it."""
    state.push(op, (ident,))


def record_delete(state, entry):
    """Keep the whole removed row for restoration."""
    state.push("DEL", entry)


def record_goal(state, cat, prev):
    """Store the previous goal value, including the absent marker."""
    state.push("GOAL", (cat, prev))


def undo(state):
    """Replay exactly one inverse action, newest first."""
    act = state.pop()
    if act is None:
        return ERR_UNDO_EMPTY
    if act.op == "INCOME" or act.op == "EXPENSE":
        state.remove(act.payload[0])
    elif act.op == "DEL":
        old = act.payload
        state.add(old)
    elif act.op == "GOAL":
        cat, prev = act.payload
        if prev is None:
            state.goals.pop(cat, None)
        else:
            state.goals[cat] = prev
    return "OK UNDO " + act.op
