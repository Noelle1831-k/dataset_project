from algo import compute_range_stats, compute_summary_stats, parse_pos_int, rank_top_categories
from models import Expense, UndoAction


class LedgerEngine:
    def __init__(self) -> None:
        self.next_id: int = 1
        self.expenses: list[Expense] = []
        self.budgets: dict[str, int] = {}
        self.cat_totals: dict[str, int] = {}
        self.undo_stack: list[UndoAction] = []
        self.total_cents: int = 0
        self.active_count: int = 0

    def _apply_delta(self, cat: str, delta: int, count_delta: int) -> None:
        if cat not in self.cat_totals:
            self.cat_totals[cat] = 0
        self.cat_totals[cat] += delta
        self.total_cents += delta
        self.active_count += count_delta

    def process_line(self, raw_line: str) -> tuple[list[str], bool]:
        tokens = raw_line.strip().split()
        if not tokens:
            return [], False
        cmd = tokens[0]

        if cmd == "QUIT":
            if len(tokens) != 1:
                return ["ERR BAD_ARG"], False
            return [], True

        if cmd == "BUDGET":
            if len(tokens) != 3:
                return ["ERR BAD_ARG"], False
            cat = tokens[1]
            cents = parse_pos_int(tokens[2])
            if cents is None:
                return ["ERR BAD_ARG"], False
            self.budgets[cat] = cents
            return [f"OK BUDGET {cat} {cents}"], False

        if cmd == "ADD":
            if len(tokens) != 4:
                return ["ERR BAD_ARG"], False
            cat = tokens[1]
            cents = parse_pos_int(tokens[2])
            label = tokens[3]
            if cents is None:
                return ["ERR BAD_ARG"], False
            eid = self.next_id
            self.next_id += 1
            self.expenses.append(Expense(id=eid, category=cat, cents=cents, label=label, active=True))
            self._apply_delta(cat, cents, 1)
            self.undo_stack.append(UndoAction(kind="ADD", expense_id=eid))
            out = [f"OK ADD {eid}"]
            if cat in self.budgets and self.cat_totals[cat] > self.budgets[cat]:
                out.append(f"ALERT OVER_BUDGET {cat} {self.cat_totals[cat]}/{self.budgets[cat]}")
            return out, False

        if cmd == "DEL":
            if len(tokens) != 2:
                return ["ERR BAD_ARG"], False
            eid = parse_pos_int(tokens[1])
            if eid is None:
                return ["ERR BAD_ARG"], False
            if eid > len(self.expenses):
                return ["ERR NOT_FOUND"], False
            exp = self.expenses[eid - 1]
            if not exp.active:
                return ["ERR NOT_FOUND"], False
            exp.active = False
            self._apply_delta(exp.category, -exp.cents, -1)
            self.undo_stack.append(UndoAction(kind="DEL", expense_id=eid))
            return [f"OK DEL {eid}"], False

        if cmd == "UNDO":
            if len(tokens) != 1:
                return ["ERR BAD_ARG"], False
            if not self.undo_stack:
                return ["ERR EMPTY_UNDO"], False
            action = self.undo_stack[-1]
            self.undo_stack = self.undo_stack[:-1]
            exp = self.expenses[action.expense_id - 1]
            if action.kind == "ADD":
                exp.active = False
                self._apply_delta(exp.category, -exp.cents, -1)
                return [f"OK UNDO ADD {exp.id}"], False
            else:
                exp.active = True
                self._apply_delta(exp.category, exp.cents, 1)
                return [f"OK UNDO DEL {exp.id}"], False

        if cmd == "RANGE":
            if len(tokens) != 3:
                return ["ERR BAD_ARG"], False
            lo = parse_pos_int(tokens[1])
            hi = parse_pos_int(tokens[2])
            if lo is None or hi is None or lo > hi:
                return ["ERR BAD_ARG"], False
            cnt, total, mn, mx = compute_range_stats(self.expenses, lo, hi)
            return [f"RANGE {cnt} {total} {mn} {mx}"], False

        if cmd == "STATS":
            if len(tokens) != 1:
                return ["ERR BAD_ARG"], False
            stats = compute_summary_stats(self.expenses)
            if stats is None:
                return ["EMPTY"], False
            n, total, mean, median, outliers = stats
            return [f"STATS {n} {total} {mean} {median} {outliers}"], False

        if cmd == "SUMMARY":
            if len(tokens) != 1:
                return ["ERR BAD_ARG"], False
            out = [f"TOTAL {self.total_cents} COUNT {self.active_count}"]
            for cat in sorted(self.cat_totals.keys()):
                spent = self.cat_totals[cat]
                if spent > 0:
                    bstr = str(self.budgets[cat]) if cat in self.budgets else "NONE"
                    out.append(f"CAT {cat} {spent} {bstr}")
            return out, False

        if cmd == "TOP":
            if len(tokens) != 2:
                return ["ERR BAD_ARG"], False
            k = parse_pos_int(tokens[1])
            if k is None:
                return ["ERR BAD_ARG"], False
            ranked = rank_top_categories(self.cat_totals, k)
            if not ranked:
                return ["EMPTY"], False
            out: list[str] = []
            for idx in range(len(ranked)):
                cat, spent = ranked[idx]
                out.append(f"TOP {idx + 1} {cat} {spent}")
            return out, False

        if cmd == "LIST":
            if len(tokens) != 2:
                return ["ERR BAD_ARG"], False
            cat = tokens[1]
            out = []
            for exp in self.expenses:
                if exp.active and exp.category == cat:
                    out.append(f"ITEM {exp.id} {exp.cents} {exp.label}")
            if not out:
                return ["EMPTY"], False
            return out, False

        return ["ERR INVALID_CMD"], False
