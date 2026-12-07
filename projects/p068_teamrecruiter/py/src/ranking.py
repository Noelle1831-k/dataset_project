from parser import has_arity, parse_positive


def score_of(player):
    return player.skill * 3 + player.potential * 2 - player.cost


def rank_players(players, limit):
    ordered = sorted(players, key=lambda item: (
        -score_of(item), -item.skill, -item.potential, item.id))
    return ordered[:limit]


def handle_rank(state, parts):
    if not state.initialized:
        return ["ERR NO_INIT"]
    if not has_arity(parts, 2):
        return ["ERR BAD_ARGS"]
    limit = parse_positive(parts[1])
    if limit is None:
        return ["ERR BAD_NUM"]
    ranked = rank_players(state.unsigned(), limit)
    lines = ["RANK " + str(len(ranked))]
    position = 1
    for player in ranked:
        lines.append("RANK " + str(position) + " " + player.id + " " +
                     str(score_of(player)))
        position += 1
    return lines
