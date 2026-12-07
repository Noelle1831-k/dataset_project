"""Integer-only statistical rollups and canonical output rendering."""


def summarize(players):
    active_hp = [p.hp for p in players if p.status == "ACTIVE"]
    total = sum(active_hp)
    mean_hp = total // len(active_hp) if active_hp else 0
    ordered = sorted(active_hp)
    if not ordered:
        median_hp = 0
    elif len(ordered) % 2 == 1:
        median_hp = ordered[len(ordered) // 2]
    else:
        middle = len(ordered) // 2
        median_hp = (ordered[middle - 1] + ordered[middle]) // 2
    top_score = max((p.score() for p in players), default=0)
    return mean_hp, median_hp, top_score


def render_stats(engine):
    players = engine.registry.players
    mean_hp, median_hp, top_score = summarize(players)
    active = engine.registry.active_count()
    down = engine.registry.down_count()
    count = engine.counters
    return ("STATS roster=" + str(len(players)) + " active=" + str(active) +
            " down=" + str(down) + " mean_hp=" + str(mean_hp) +
            " median_hp=" + str(median_hp) + " top_score=" + str(top_score) +
            " registered=" + str(count.total_registered) +
            " removed=" + str(count.total_removed) +
            " strikes=" + str(count.total_strikes) +
            " damage=" + str(count.total_damage) +
            " kos=" + str(count.knockouts) +
            " journal=" + str(engine.journal.history_size()))


def render_rank(players, mode):
    lines = ["RANK count=" + str(len(players)) + " sort=" + mode]
    position = 1
    for player in players:
        line = ("#" + str(position) + " id=" + player.pid +
                " score=" + str(player.score()) +
                " wins=" + str(player.wins) +
                " damage=" + str(player.damage) +
                " hp=" + str(player.hp) + " status=" + player.status)
        lines.append(line)
        position += 1
    return lines
