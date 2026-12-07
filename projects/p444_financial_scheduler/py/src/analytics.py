from query import scan


def summary_line(store, low, high):
    entries = scan(store, low, high, None)
    income = 0
    expense = 0
    expense_values = []
    category_totals = {}
    for entry in entries:
        if entry.kind == "INCOME":
            income += entry.amount
        else:
            expense += entry.amount
            expense_values.append(entry.amount)
            category_totals[entry.category] = category_totals.get(entry.category, 0) + entry.amount
    net = income - expense
    expense_count = len(expense_values)
    average = expense // expense_count if expense_count else 0
    median = 0
    if expense_count:
        expense_values.sort()
        middle = expense_count // 2
        if expense_count % 2 == 1:
            median = expense_values[middle]
        else:
            median = (expense_values[middle - 1] + expense_values[middle]) // 2
    top_category = "NONE"
    if category_totals:
        top_category = min(category_totals, key=lambda name: (-category_totals[name], name))
    return (
        f"SUMMARY income={income} expense={expense} net={net} count={len(entries)} "
        f"avg_expense={average} median_expense={median} top_category={top_category}"
    )
