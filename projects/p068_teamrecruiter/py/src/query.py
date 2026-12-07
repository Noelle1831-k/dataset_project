from parser import has_arity, parse_nonneg, token_ok


def matches_query(player, role, minimum_skill, maximum_cost):
    if player.signed:
        return False
    if role != "*" and player.role != role:
        return False
    if player.skill < minimum_skill:
        return False
    if player.cost > maximum_cost:
        return False
    return True


def handle_query(state, parts):
    if not state.initialized:
        return ["ERR NO_INIT"]
    if not has_arity(parts, 4):
        return ["ERR BAD_ARGS"]
    role = parts[1]
    minimum_skill = parse_nonneg(parts[2])
    maximum_cost = parse_nonneg(parts[3])
    if not token_ok(role):
        return ["ERR BAD_ARGS"]
    if minimum_skill is None or maximum_cost is None:
        return ["ERR BAD_NUM"]
    matches = []
    for player in state.unsigned():
        if matches_query(player, role, minimum_skill, maximum_cost):
            matches.append(player)
    matches.sort(key=lambda item: item.id)
    lines = ["COUNT " + str(len(matches))]
    for player in matches:
        lines.append("PLAYER " + player.id + " " + str(player.skill) + " " +
                     str(player.potential) + " " + str(player.cost))
    return lines
