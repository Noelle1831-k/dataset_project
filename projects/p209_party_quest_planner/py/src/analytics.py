"""Aggregate counters, integer averages and the STATS report."""
import ranking
import store


def count_assigned(state):
    assigned = 0
    for mid in state.members:
        if state.members[mid]["quest"] != 0:
            assigned += 1
    return assigned


def count_status(state, status):
    total = 0
    for qid in state.quests:
        if state.quests[qid]["status"] == status:
            total += 1
    return total


def cmd_stats(state, hist, tokens):
    if len(tokens) != 1:
        return ["ERR SYNTAX"]
    member_count = len(state.members)
    assigned = count_assigned(state)
    quest_count = len(state.quests)
    open_count = count_status(state, store.OPEN)
    done_count = count_status(state, store.DONE)
    overdue_count = count_status(state, store.OVERDUE)
    work_total = 0
    for qid in state.quests:
        work_total += state.quests[qid]["work"]
    score_total = 0
    for qid in state.quests:
        if state.quests[qid]["status"] == store.OPEN:
            score_total += ranking.score_quest(state, state.quests[qid])["score"]
    avg_score = 0
    if open_count > 0:
        avg_score = score_total // open_count
    power_total = 0
    for mid in state.members:
        power_total += state.members[mid]["power"]
    avg_power = 0
    if member_count > 0:
        avg_power = power_total // member_count
    return [
        "STATS MEMBERS %d ASSIGNED %d QUESTS %d OPEN %d DONE %d OVERDUE %d "
        "WORK %d ALERTS %d AVGSCORE %d AVGPOW %d"
        % (
            member_count,
            assigned,
            quest_count,
            open_count,
            done_count,
            overdue_count,
            work_total,
            state.alerts,
            avg_score,
            avg_power,
        )
    ]
