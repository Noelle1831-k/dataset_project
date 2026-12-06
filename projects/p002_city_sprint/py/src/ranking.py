def rank_key(racer):
    if racer.finished:
        return (0, racer.finish_tick, racer.rid)
    return (1, -racer.progress, racer.rid)


def ranked(state):
    return sorted(state.racers, key=rank_key)


def leader(state):
    ordered = ranked(state)
    if not ordered:
        return None
    return ordered[0]


def finished_count(state):
    count = 0
    for racer in state.racers:
        if racer.finished:
            count += 1
    return count


def best_progress(state):
    best = 0
    for racer in state.racers:
        if racer.progress > best:
            best = racer.progress
    return best


def print_rank(state, limit):
    ordered = ranked(state)
    shown = min(limit, len(ordered))
    print("RANK {}".format(shown))
    for place in range(1, shown + 1):
        racer = ordered[place - 1]
        status = "FIN" if racer.finished else "RUN"
        print("{} {} {} {}".format(place, racer.rid, racer.progress, status))
