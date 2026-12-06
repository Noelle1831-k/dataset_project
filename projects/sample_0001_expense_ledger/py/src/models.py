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
