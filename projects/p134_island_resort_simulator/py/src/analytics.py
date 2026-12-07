from store import active_guests, type_exists, total_appeal, total_capacity, occupied_party


def metrics(kind, size):
    if kind == "HOTEL":
        return (700 + 200 * size, 40 + 10 * size, 4 * size, 5 * size)
    if kind == "RESTAURANT":
        return (500 + 150 * size, 30 + 8 * size, 3 * size, 4 * size)
    if kind == "WATER":
        return (600 + 180 * size, 35 + 9 * size, 2 * size, 6 * size)
    return (650 + 220 * size, 45 + 11 * size, 2 * size, 7 * size)


def satisfaction(state, guest, cap, appeal, occupied):
    value = 40 + min(30, appeal // 10)
    if guest.pref == "ANY":
        value += 10
    elif type_exists(state, guest.pref):
        value += 20
    else:
        value -= 15
    if occupied > cap:
        value -= (occupied - cap) * 3
    if value < 0:
        return 0
    if value > 100:
        return 100
    return value


def distribute(state, guest, amount):
    if guest.pref == "ANY":
        candidates = list(state.facilities)
    else:
        candidates = [f for f in state.facilities if f.kind == guest.pref]
    if len(candidates) == 0:
        return
    denom = sum(f.appeal for f in candidates)
    if denom <= 0:
        return
    left = amount
    for f in candidates:
        share = amount * f.appeal // denom
        f.income += share
        left -= share
    target = min(candidates, key=lambda f: f.fid)
    target.income += left


def average(total, count):
    if count <= 0:
        return 0
    return total // count


def score(facility):
    return facility.income * 100 + facility.appeal * 10 + facility.capacity
