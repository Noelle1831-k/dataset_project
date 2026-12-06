"""Aggregate statistics: totals, integer mean/median, extremes and outliers."""

from store import ARMY_LIMIT


def median_income(incomes):
    """Lower median of already collected incomes; 0 for an empty kingdom."""
    if not incomes:
        return 0
    ordered = sorted(incomes)
    return ordered[(len(ordered) - 1) // 2]


def collect_incomes(state):
    """Plain list of every structure income, id order preserved."""
    values = []
    for sid in state.ordered_ids():
        values.append(state.get(sid).income)
    return values


def summarize(state):
    """Full STATS line built from exact integer accumulators."""
    structures = []
    for sid in state.ordered_ids():
        structures.append(state.get(sid))
    count = len(structures)
    total_income = 0
    total_cost = 0
    max_income = 0
    min_income = 0
    for index in range(count):
        structure = structures[index]
        total_income += structure.income
        total_cost += structure.total_cost()
        if index == 0:
            min_income = structure.income
        if max_income < structure.income:
            max_income = structure.income
        if min_income > structure.income:
            min_income = structure.income
    mean = total_income // count if count > 0 else 0
    median = median_income(collect_incomes(state))
    outliers = 0
    for structure in structures:
        if structure.income > mean * 2:
            outliers += 1
    upkeep = state.army // 2
    if upkeep > ARMY_LIMIT:
        upkeep = ARMY_LIMIT
    return "STATS {} {} {} {} {} {} {} {} {} {} {} {}".format(
        count, total_income, mean, median, max_income, min_income,
        total_cost, state.army, upkeep, state.wins, state.turn, outliers)
