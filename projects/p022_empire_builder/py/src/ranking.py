"""Deterministic multi-key ranking of empire assets."""

import store


def collect(emp):
    rows = []
    for key in store.BUILDING_ORDER:
        if emp.buildings[key] > 0:
            rows.append([key, emp.buildings[key]])
    for key in store.UNIT_ORDER:
        if emp.units[key] > 0:
            rows.append([key, emp.units[key]])
    return rows


def before(a, b):
    if a[1] != b[1]:
        return a[1] > b[1]
    return a[0] < b[0]


def sort_rows(rows):
    i = 1
    while i < len(rows):
        j = i
        while j > 0 and before(rows[j], rows[j - 1]):
            rows[j], rows[j - 1] = rows[j - 1], rows[j]
            j -= 1
        i += 1
    return rows


def top_k(emp, k):
    rows = sort_rows(collect(emp))
    if k < len(rows):
        rows = rows[:k]
    return rows


def strongest(emp):
    rows = collect(emp)
    if not rows:
        return None
    best = rows[0]
    for row in rows[1:]:
        if before(row, best):
            best = row
    return best
