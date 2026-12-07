"""Integer-only party scoring and roster aggregate statistics."""

CLASS_BONUS = 25
ROLE_BONUS = 100
PAIR_BONUS = 60


def evaluate_party(roster, party):
    if not party:
        return 0, 0, 0, 0
    by_id = {}
    for ch in roster:
        by_id[ch["id"]] = ch
    chosen = []
    for cid in party:
        ch = by_id.get(cid)
        if ch is not None:
            chosen.append(ch)
    base = 0
    classes = set()
    for ch in chosen:
        base += ch["power"]
        classes.add(ch["cls"])
    pair = 0
    i = 0
    count = len(chosen)
    while i < count:
        j = i + 1
        while j < count:
            left = chosen[i]
            right = chosen[j]
            total = left["synergy"] + right["synergy"]
            if left["cls"] == right["cls"]:
                pair += total // 4
            else:
                pair += total // 2
            j += 1
        i += 1
    bonus = len(classes) * CLASS_BONUS
    if "tank" in classes:
        bonus += ROLE_BONUS
    if "healer" in classes:
        bonus += ROLE_BONUS
    if "tank" in classes and "healer" in classes:
        bonus += PAIR_BONUS
    return base + pair + bonus, base, pair, bonus


def roster_stats(roster):
    count = len(roster)
    if count == 0:
        return 0, 0, 0, 0, 0, 0
    total = 0
    low = roster[0]["power"]
    high = roster[0]["power"]
    classes = set()
    for ch in roster:
        power = ch["power"]
        total += power
        if power < low:
            low = power
        if power > high:
            high = power
        classes.add(ch["cls"])
    return count, total, total // count, low, high, len(classes)
