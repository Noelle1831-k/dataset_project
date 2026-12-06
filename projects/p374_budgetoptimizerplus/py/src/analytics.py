"""Aggregate statistics, savings-goal progress and recommendation reports."""

from parser import MAX_MONEY

def compute_stats(state):
    """Return (count, total, avg, median, max, min) using integer arithmetic."""
    amounts = []
    total = 0
    for expense in state.expenses.values():
        amounts.append(expense.amount)
        total += expense.amount
    count = len(amounts)
    if count == 0:
        return (0, 0, 0, 0, 0, 0)
    amounts.sort()
    average = total // count
    if count % 2 == 0:
        middle = (amounts[count // 2 - 1] + amounts[count // 2]) // 2
    else:
        middle = amounts[count // 2]
    return (count, total, average, middle, amounts[count - 1], amounts[0])

def report_stats(state):
    """Render count/total/average/median/extremes plus balance and budget health."""
    count, total, average, middle, high, low = compute_stats(state)
    lines = ["STATS " + str(count) + " " + str(total) + " " + str(average) + " "
             + str(middle) + " " + str(high) + " " + str(low)]
    lines.append("REMAIN " + str(state.balance) + " " + str(state.remaining()))
    over = 0
    for category in state.budgets:
        if state.category_spend(category) > state.budgets[category]:
            over += 1
    lines.append("BUDGETS " + str(len(state.budgets)) + " " + str(over))
    return lines

def goal_pct(goal):
    pct = goal.saved * 10000 // goal.target
    if pct > 10000:
        pct = 10000
    return pct

def goal_rows(state):
    """Sort goals by exact saved/target ratio descending, then by id."""
    rows = []
    for goal in state.goals.values():
        rows.append(goal)
    rows.sort(key=lambda goal: (-(goal.saved * goal.target), goal.gid))
    return rows

def report_goals(state):
    """Render savings progress, remaining months and totals."""
    rows = goal_rows(state)
    lines = []
    saved_sum = 0
    target_sum = 0
    for goal in rows:
        if goal.saved >= goal.target:
            months_left = 0
        else:
            months_left = (goal.target - goal.saved + goal.monthly - 1) // goal.monthly
        lines.append("G " + str(goal.gid) + " " + str(goal.saved) + " "
                     + str(goal.target) + " " + str(goal_pct(goal)) + " "
                     + str(months_left))
        saved_sum += goal.saved
        target_sum += goal.target
    lines.append("SUM " + str(len(rows)) + " " + str(saved_sum) + " " + str(target_sum))
    return lines

def recommendation_rows(state):
    """Collect capped categories whose spend exceeds the configured limit."""
    rows = []
    for category in state.budgets:
        limit = state.budgets[category]
        spend = state.category_spend(category)
        if spend > limit:
            rows.append((category, spend - limit, limit))
    rows.sort(key=lambda row: (-row[1], row[0]))
    return rows

def report_rec(state):
    """Render at most three cut recommendations and total recoverable cents."""
    rows = recommendation_rows(state)
    lines = []
    potential = 0
    shown = 0
    for row in rows:
        potential += row[1]
        if shown < 3:
            lines.append("REC " + str(shown + 1) + " " + row[0] + " "
                         + str(row[1]) + " " + str(row[2]))
            shown += 1
    lines.append("POTENTIAL " + str(potential))
    return lines

def savings_rate(state):
    """Integer basis points of income left after spending, capped at 10000."""
    if state.balance == 0:
        return 0
    left = state.balance - state.total_spend()
    if left <= 0:
        return 0
    rate = left * 10000 // state.balance
    if rate > 10000:
        rate = 10000
    return rate
