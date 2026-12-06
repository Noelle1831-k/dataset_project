"""Predicate and scan helpers shared by reporting commands."""

import store


def status_of(proj, tick):
    """Derived lifecycle status: DONE beats LATE beats ACTIVE."""
    if proj["progress"] >= store.PROGRESS_MAX:
        return store.STATUS_DONE
    if tick > proj["deadline"]:
        return store.STATUS_LATE
    return store.STATUS_ACTIVE


def status_name(code):
    return store.STATUS_NAMES[code]


def live_projects(state):
    """Insertion-ordered list of occupied slots."""
    rows = []
    for proj in state.projects:
        if proj["active"]:
            rows.append(proj)
    return rows


def status_counts(state):
    """Counts of ACTIVE, DONE and LATE projects as a 3-tuple."""
    counts = [0, 0, 0]
    for proj in state.projects:
        if not proj["active"]:
            continue
        code = proj["status"]
        if code < 0 or code > 2:
            code = store.STATUS_ACTIVE
        counts[code] += 1
    return counts[0], counts[1], counts[2]


def progress_total(state):
    total = 0
    for proj in state.projects:
        if proj["active"]:
            total += proj["progress"]
    return total


def spent_total(state):
    total = 0
    for proj in state.projects:
        if proj["active"]:
            total += proj["spent"]
    return total


def matches_status(proj, wanted):
    """Filter predicate used by ranked listings that restrict a status."""
    if wanted == "ANY":
        return True
    return status_name(proj["status"]) == wanted


def budget_left(state):
    remaining = state.org_budget - state.budget_used
    if remaining < 0:
        return 0
    return remaining
