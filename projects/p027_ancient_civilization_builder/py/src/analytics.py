from ranking import top_line


def totals(state):
    built = len(state["items"])
    active = 0
    level_sum = 0
    workers = 0
    for it in state["items"]:
        if not it["active"]:
            continue
        active += 1
        level_sum += it["level"]
        workers += it["workers"]
    return {
        "built": built,
        "active": active,
        "level_sum": level_sum,
        "workers": workers,
    }


def mean_level(state):
    total = totals(state)
    if total["active"] == 0:
        return 0
    return total["level_sum"] // total["active"]


def stats_lines(state):
    total = totals(state)
    lines = []
    lines.append("TURN %d" % state["turn"])
    lines.append("GOLD %d" % state["gold"])
    lines.append("FOOD %d" % state["food"])
    lines.append("FAITH %d" % state["faith"])
    lines.append("BUILT %d" % total["built"])
    lines.append("ACTIVE %d" % total["active"])
    lines.append("LEVELSUM %d" % total["level_sum"])
    lines.append("WORKERS %d" % total["workers"])
    lines.append(top_line(state))
    lines.append("FAMINE %d" % state["famine"])
    lines.append("END")
    return lines
