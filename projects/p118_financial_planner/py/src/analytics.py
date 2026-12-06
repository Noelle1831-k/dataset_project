"""Integer-only financial aggregates and stable report formatting."""
from ranking import basis_points, budget_status, spent_by_category, top_categories


def report(store):
    income = 0
    expense = 0
    expense_count = 0
    for txn in store.txns:
        if txn["kind"] == "IN":
            income += txn["amount"]
        else:
            expense += txn["amount"]
            expense_count += 1
    average = expense // expense_count if expense_count else 0
    lines = ["REPORT TXNS=%d INCOME=%d EXPENSE=%d NET=%d AVG_EXP=%d" %
             (len(store.txns), income, expense, income - expense, average)]
    spends = spent_by_category(store)
    total_limit = 0
    over_count = 0
    budgets = sorted(store.budgets, key=lambda budget: budget["cat"])
    for budget in budgets:
        total_limit += budget["limit"]
        if budget_status(spends.get(budget["cat"], 0), budget["limit"]) == "OVER":
            over_count += 1
    lines.append("BUDGETS %d %d %d" % (len(budgets), total_limit, over_count))
    for index, pair in enumerate(top_categories(store, 3), 1):
        category, spent = pair
        found = store.find_budget(category)
        limit = found["limit"] if found is not None else 0
        lines.append("TOP %d %s %d %d %d %s" %
                     (index, category, spent, limit, basis_points(spent, limit),
                      budget_status(spent, limit)))
    for budget in budgets:
        spent = spends.get(budget["cat"], 0)
        lines.append("BUDGET %s %d %d %d %s" %
                     (budget["cat"], budget["limit"], spent,
                      basis_points(spent, budget["limit"]),
                      budget_status(spent, budget["limit"])))
    return "\n".join(lines)
