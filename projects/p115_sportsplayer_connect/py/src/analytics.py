"""Aggregate statistics plus the textual report renderers."""

from query import compatible_pair_count, players_with_games


def skill_mean(players):
    if not players:
        return 0
    total = 0
    for player in players:
        total += player.skill
    return total // len(players)


def skill_median(players):
    if not players:
        return 0
    values = sorted(player.skill for player in players)
    return values[(len(values) - 1) // 2]


def top_sport(players):
    counts = {}
    for player in players:
        sport = player.sport
        if sport in counts:
            counts[sport] = counts[sport] + 1
        else:
            counts[sport] = 1
    best = "-"
    best_count = 0
    for sport in sorted(counts.keys()):
        if counts[sport] > best_count:
            best = sport
            best_count = counts[sport]
    return best, best_count


def session_minutes(store):
    minutes = 0
    for session in store.sessions:
        minutes += session.duration()
    return minutes


def stats_lines(store):
    players = store.players
    sport, count = top_sport(players)
    return [
        "PLAYERS " + str(len(players)),
        "SESSIONS " + str(len(store.sessions)),
        "MINUTES " + str(session_minutes(store)),
        "AVG_SKILL " + str(skill_mean(players)),
        "MEDIAN_SKILL " + str(skill_median(players)),
        "PAIRS " + str(compatible_pair_count(store)),
        "TOP_SPORT " + sport + " " + str(count),
        "ACTIVE " + str(players_with_games(store)),
    ]


def find_lines(rows):
    lines = ["FIND " + str(len(rows))]
    rank = 1
    for row in rows:
        lines.append(str(rank) + " " + row["pid"] + " " + str(row["score"])
                     + " " + str(row["overlap"]) + " " + str(row["gap"]))
        rank += 1
    return "\n".join(lines)
