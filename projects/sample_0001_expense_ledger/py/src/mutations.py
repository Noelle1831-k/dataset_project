from history import record_action
from store import Expense, LedgerStore


def set_category_budget(store: LedgerStore, cat: str, cents: int) -> list[str]:
    store.budgets[cat] = cents
    return [f"OK BUDGET {cat} {cents}"]


def add_expense_entry(store: LedgerStore, cat: str, cents: int, label: str) -> list[str]:
    eid = store.next_id
    store.next_id += 1
    entry = Expense(id=eid, category=cat, cents=cents, label=label, active=True)
    store.expenses.append(entry)
    store.apply_delta(cat, cents, 1)
    record_action(store, "ADD", eid)
    out = [f"OK ADD {eid}"]
    if cat in store.budgets and store.cat_totals[cat] > store.budgets[cat]:
        limit = store.budgets[cat]
        spent = store.cat_totals[cat]
        out.append(f"ALERT OVER_BUDGET {cat} {spent}/{limit}")
    return out


def delete_expense_entry(store: LedgerStore, eid: int) -> list[str]:
    exp = store.get_expense(eid)
    if exp is None or not exp.active:
        return ["ERR NOT_FOUND"]
    exp.active = False
    store.apply_delta(exp.category, -exp.cents, -1)
    record_action(store, "DEL", eid)
    return [f"OK DEL {eid}"]
