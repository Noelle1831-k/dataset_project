def ranked_players(state):
    rows = []
    for index in range(state.count):
        player = state.players[index]
        rows.append((index, player.remaining, player.used, player.turns))
    rows.sort(key=lambda row: (-row[1], row[2], row[0]))
    return rows


def format_rank(state):
    rows = ranked_players(state)
    parts = ["RANK", str(len(rows))]
    for row in rows:
        parts.append(str(row[0] + 1))
        parts.append(str(row[1]))
        parts.append(str(row[2]))
    return " ".join(parts)


def best_player(state):
    rows = ranked_players(state)
    if len(rows) == 0:
        return 0
    return rows[0][0] + 1
