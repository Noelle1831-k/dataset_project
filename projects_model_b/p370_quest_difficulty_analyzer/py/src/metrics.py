"""Integer statistics and canonical output rendering."""

def mean_score(quests):
    if not quests:
        return 0
    total = 0
    for quest in quests:
        total += quest.score()
    return total // len(quests)

def median_score(quests):
    if not quests:
        return 0
    values = sorted(quest.score() for quest in quests)
    middle = len(values) // 2
    if len(values) % 2:
        return values[middle]
    return (values[middle - 1] + values[middle]) // 2

def percentile_score(quests, pct):
    """Nearest-rank percentile over ascending integer scores."""
    if not quests:
        return 0
    values = sorted(quest.score() for quest in quests)
    index = (len(values) * pct + 99) // 100 - 1
    return values[max(0, min(index, len(values) - 1))]

def summary(quests):
    return {
        "count": len(quests),
        "mean": mean_score(quests),
        "median": median_score(quests),
        "p90": percentile_score(quests, 90),
    }

def render_quests(quests, label):
    lines = [f"{label} count={len(quests)}"]
    for quest in quests:
        lines.append(quest.line())
    return lines

def render_leaderboard(rows):
    stats = summary(rows)
    if stats["count"] == 0:
        return ["ERR EMPTY"]
    header = (f"LEADERBOARD count={stats['count']} mean={stats['mean']} "
              f"median={stats['median']} p90={stats['p90']}")
    lines = [header]
    for index, quest in enumerate(rows, 1):
        lines.append(f"RANK {index} id={quest.qid} score={quest.score()} band={quest.band()}")
    return lines

def render_band_table(quests):
    table = {"easy": 0, "moderate": 0, "hard": 0, "brutal": 0}
    for quest in quests:
        table[quest.band()] += 1
    return table
