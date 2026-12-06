from store import LedgerStore, UndoAction


def record_action(store: LedgerStore, kind: str, expense_id: int) -> None:
    store.undo_stack.append(UndoAction(kind=kind, expense_id=expense_id))


def undo_depth(store: LedgerStore) -> int:
    return len(store.undo_stack)


def revert_last_action(store: LedgerStore) -> list[str]:
    if not store.undo_stack:
        return ["ERR EMPTY_UNDO"]
    action = store.undo_stack[-1]
    store.undo_stack = store.undo_stack[:-1]
    exp = store.get_expense(action.expense_id)
    if exp is None:
        return ["ERR NOT_FOUND"]
    if action.kind == "ADD":
        exp.active = False
        store.apply_delta(exp.category, -exp.cents, -1)
        return [f"OK UNDO ADD {exp.id}"]
    else:
        exp.active = True
        store.apply_delta(exp.category, exp.cents, 1)
        return [f"OK UNDO DEL {exp.id}"]
