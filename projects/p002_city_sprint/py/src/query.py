def racer_line(racer):
    status = 1 if racer.finished else 0
    return "RACER {} {} {} {} {} {}".format(
        racer.rid, racer.name, racer.progress, racer.stamina, status, racer.finish_tick
    )


def print_racer(racer):
    print(racer_line(racer))


def query_one(state, rid):
    for racer in state.racers:
        if racer.rid == rid:
            return racer
    return None


def matching_racers(state, minimum):
    selected = []
    for racer in state.racers:
        if racer.progress >= minimum:
            selected.append(racer)
    selected.sort(key=lambda racer: racer.rid)
    return selected


def query_all(state, minimum):
    selected = matching_racers(state, minimum)
    print("COUNT {}".format(len(selected)))
    for racer in selected:
        print(racer_line(racer))
    return len(selected)
