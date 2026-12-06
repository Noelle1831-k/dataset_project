"""Deterministic progress ranking and greedy budgeted planning."""


def score(session):
    if session.minutes <= 0:
        return 0
    return (session.logged * 10000) // session.minutes


def order_by_score(sessions):
    return sorted(sessions, key=lambda item: (-score(item), -item.minutes, item.sid))


def run_rank(store, top_k):
    ranked = order_by_score(store.ordered())
    shown = ranked[:top_k]
    lines = ["RANK " + str(len(shown))]
    position = 0
    for session in shown:
        position += 1
        lines.append("R " + str(position) + " " + session.sid + " " + str(score(session)))
    return lines


def order_by_plan(sessions):
    return sorted(sessions, key=lambda item: (-item.priority, item.minutes, item.sid))


def run_plan(store, budget):
    ordered = order_by_plan(store.ordered())
    used = 0
    picks = []
    for session in ordered:
        if session.minutes > budget - used:
            continue
        used = used + session.minutes
        picks.append(session)
    lines = ["PLAN " + str(used) + " " + str(len(picks))]
    for session in picks:
        lines.append("PICK " + session.sid + " " + str(session.minutes))
    return lines
