from store import Racer, TRACK_LEN


def add_racer(state, rid, name, speed, handling, stamina):
    if not state.initialized:
        return "STATE"
    if len(state.racers) >= state.capacity:
        return "FULL"
    for racer in state.racers:
        if racer.rid == rid:
            return "DUP"
    state.racers.append(Racer(rid, name, speed, handling, stamina))
    return None


def delete_racer(state, rid):
    if not state.initialized:
        return "STATE"
    for index, racer in enumerate(state.racers):
        if racer.rid == rid:
            del state.racers[index]
            return None
    return "NOTFOUND"


def _draft_bonus(racer, before):
    bonus = 0
    for other in before:
        if other[0] == racer.rid or other[2]:
            continue
        gap = other[1] - before_by_id(before, racer.rid)
        if 0 < gap <= 120:
            bonus = 10
            break
    return bonus


def before_by_id(before, rid):
    for item in before:
        if item[0] == rid:
            return item[1]
    return 0


def step_race(state, ticks):
    if not state.initialized:
        return "STATE"
    if ticks < 1 or ticks > 200:
        return "ARG"
    for _ in range(ticks):
        before = [(r.rid, r.progress, r.finished) for r in state.racers]
        absolute_tick = state.elapsed + 1
        for racer in state.racers:
            if racer.finished:
                continue
            bonus = _draft_bonus(racer, before)
            penalty = 0
            if (absolute_tick + racer.rid) % 5 == 0:
                penalty = 40 - racer.handling * 3
                if penalty < 0:
                    penalty = 0
            gain = racer.speed + racer.stamina // 20 - penalty + bonus
            if gain < 1:
                gain = 1
            racer.progress += gain
            if racer.stamina > 0:
                racer.stamina -= 1
            if racer.progress >= TRACK_LEN and not racer.finished:
                racer.finished = True
                racer.finish_tick = absolute_tick
        state.elapsed += 1
    return None
