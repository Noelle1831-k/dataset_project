from dataclasses import dataclass


@dataclass
class Expense:
    id: int
    category: str
    cents: int
    label: str
    active: bool = True


@dataclass
class UndoAction:
    kind: str
    expense_id: int


class LedgerStore:
    def __init__(self) -> None:
        self.next_id: int = 1
        self.expenses: list[Expense] = []
        self.budgets: dict[str, int] = {}
        self.cat_totals: dict[str, int] = {}
        self.undo_stack: list[UndoAction] = []
        self.total_cents: int = 0
        self.active_count: int = 0

    def get_expense(self, eid: int) -> Expense | None:
        if eid < 1 or eid > len(self.expenses):
            return None
        return self.expenses[eid - 1]

    def apply_delta(self, cat: str, delta: int, count_delta: int) -> None:
        if cat not in self.cat_totals:
            self.cat_totals[cat] = 0
        self.cat_totals[cat] += delta
        self.total_cents += delta
        self.active_count += count_delta
