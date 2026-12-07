"""Integer physics simulation and aggregate statistics."""

WEATHER_FACTORS = (10000, 7800, 5200)
MODE_PENALTY = (2, 0, 5)
TRACK_PENALTY = (0, 3, 0, 1)
TRACK_GRIP_LOSS = (0, 0, 500, 0)


def effective_grip(grip, track):
    value = grip - TRACK_GRIP_LOSS[track]
    if value < 0:
        return 0
    return value


def simulate(hp, mass, grip, mode, tuned, track, ticks, laps, weather):
    grip_value = effective_grip(grip, track)
    base = (hp * 1000) // mass
    grip_speed = (base * grip_value) // 10000
    factor = WEATHER_FACTORS[weather]
    eff = (grip_speed * factor) // 10000
    tick_gain = (eff * 3) // 10 + tuned * 7
    penalty = MODE_PENALTY[mode] + TRACK_PENALTY[track]
    distance = 0
    tick = 0
    while tick < ticks:
        net = tick_gain - penalty
        if net < 0:
            net = 0
        distance += net
        tick += 1
    return distance * laps


def race_score(total, mass):
    return (total * 1000) // (mass + 100)


def weather_for(state, track):
    override = state.overrides[track]
    if override >= 0:
        return override
    return state.weather


def score_of_race(state, race):
    car = state.cars.get(race.cid)
    if car is None:
        return 0
    return race_score(race.total, car.mass)


def best_race(state, cid):
    best = None
    for race in state.races:
        if race.cid != cid:
            continue
        if best is None:
            best = race
        elif race.total > best.total:
            best = race
        elif race.total == best.total and race.rid < best.rid:
            best = race
    return best


def best_score(state):
    best = -1
    for race in state.races:
        value = score_of_race(state, race)
        if value > best:
            best = value
    return best if best > 0 else 0


def global_stats(state):
    count = len(state.races)
    total = 0
    for race in state.races:
        total += race.total
    avg = total // count if count > 0 else 0
    return len(state.cars), count, total, avg, best_score(state)


def car_stats(state, cid):
    count = 0
    total = 0
    best = 0
    for race in state.races:
        if race.cid != cid:
            continue
        count += 1
        total += race.total
        if race.total > best:
            best = race.total
    avg = total // count if count > 0 else 0
    return count, total, avg, best
