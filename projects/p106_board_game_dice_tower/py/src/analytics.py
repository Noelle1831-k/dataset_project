"""Integer-only aggregate statistics and state reporting."""

def summarize(state):
    rolls = state["rolls"]
    dice_count = 0
    total = 0
    for roll in rolls:
        dice_count += len(roll["faces"])
        total += roll["total"]
    mean = 0
    if dice_count > 0:
        mean = total // dice_count
    totals = sorted([roll["total"] for roll in rolls])
    median = 0
    if len(totals) > 0:
        median = totals[(len(totals) - 1) // 2]
    best = 0
    worst = 0
    if len(rolls) > 0:
        best = totals[-1]
        worst = totals[0]
    return (len(rolls), dice_count, total, mean, median, best, worst)


def distribution(state):
    counts = {}
    sides = state["sides"]
    for roll in state["rolls"]:
        for face in roll["faces"]:
            counts[face] = counts.get(face, 0) + 1
    parts = []
    face = 1
    while face <= sides:
        if face in counts:
            parts.append("%d:%d" % (face, counts[face]))
        face += 1
    return "DIST " + " ".join(parts)


def cmd_stats(state):
    rolls, dice_count, total, mean, median, best, worst = summarize(state)
    head = "STATS rolls=%d dice=%d total=%d mean=%d median=%d best=%d worst=%d"
    line = head % (rolls, dice_count, total, mean, median, best, worst)
    return [line, distribution(state)]


def cmd_state(state):
    line = "STATE sides=%d dice=%d levels=%d seed=%d rolls=%d next=%d hist=%d"
    values = (
        state["sides"],
        state["dice"],
        state["levels"],
        state["seed"],
        len(state["rolls"]),
        state["next_id"],
        len(state["history"]),
    )
    return [line % values]
