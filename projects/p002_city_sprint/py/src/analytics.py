import ranking


def average_progress(total, count):
    if count <= 0:
        return 0
    return total // count


def totals(state):
    count = len(state.racers)
    total = 0
    for racer in state.racers:
        total += racer.progress
    average = average_progress(total, count)
    finished = ranking.finished_count(state)
    best = ranking.best_progress(state)
    return count, total, average, finished, best


def print_stats(state):
    count, total, average, finished, best = totals(state)
    top = ranking.leader(state)
    leader_id = top.rid if top is not None else "-"
    print(
        "STATS racers={} total={} avg={} finished={} leader={} best={}".format(
            count, total, average, finished, leader_id, best
        )
    )
