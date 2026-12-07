"""Aggregate statistics: totals, integer means, lower medians and shares."""

import store


def totals(st):
    income = 0
    expense = 0
    for e in st.incomes():
        income += e.amount
    for e in st.expenses():
        expense += e.amount
    return income, expense


def goal_block(st):
    count = 0
    goal_sum = 0
    covered = 0
    for e in st.expenses():
        goal_sum += e.goal
        if e.goal <= 0:
            continue
        if e.amount > e.goal:
            count += 1
        ratio_bp = (e.amount * 10000) // e.goal
        if ratio_bp >= 10000:
            covered += e.amount
    return count, goal_sum, covered


def averages(st):
    exps = st.expenses()
    incs = st.incomes()
    exp_total = 0
    for e in exps:
        exp_total += e.amount
    inc_total = 0
    for e in incs:
        inc_total += e.amount
    avg_exp = exp_total // len(exps) if len(exps) > 0 else 0
    avg_inc = inc_total // len(incs) if len(incs) > 0 else 0
    return avg_exp, avg_inc


def lower_median(values):
    if len(values) == 0:
        return 0
    ordered = sorted(values)
    idx = (len(ordered) - 1) // 2
    return ordered[idx]


def medians(st):
    exp_amounts = []
    for e in st.expenses():
        exp_amounts.append(e.amount)
    inc_amounts = []
    for e in st.incomes():
        inc_amounts.append(e.amount)
    return lower_median(exp_amounts), lower_median(inc_amounts)


def top_category(st):
    buckets = {}
    order = []
    for e in st.expenses():
        if e.cat not in buckets:
            buckets[e.cat] = 0
            order.append(e.cat)
        buckets[e.cat] += e.amount
    if len(order) == 0:
        return "-", 0, 0
    best = order[0]
    best_total = buckets[best]
    for cat in order:
        total = buckets[cat]
        if total > best_total:
            best = cat
            best_total = total
        elif total == best_total and cat < best:
            best = cat
            best_total = total
    exp_total = 0
    for e in st.expenses():
        exp_total += e.amount
    if exp_total == 0:
        return best, best_total, 0
    share = (best_total * 10000) // exp_total
    return best, best_total, share


def stats(st, tokens):
    if len(tokens) != 1:
        return ["ERR SYNTAX"]
    income, expense = totals(st)
    net = income - expense
    balance = net if net > 0 else 0
    count, goal_sum, covered = goal_block(st)
    avg_exp, avg_inc = averages(st)
    med_exp, med_inc = medians(st)
    cat, cat_total, share = top_category(st)
    lines = []
    lines.append("BAL %d %d %d %d" % (income, expense, net, balance))
    lines.append("GOALS %d %d %d" % (count, goal_sum, covered))
    lines.append("AVG %d %d" % (avg_exp, avg_inc))
    lines.append("MED %d %d" % (med_exp, med_inc))
    lines.append("TOP %s %d %d" % (cat, cat_total, share))
    return lines
