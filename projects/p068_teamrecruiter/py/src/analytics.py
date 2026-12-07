def compute_stats(state):
    players = state.players
    total_players = len(players)
    total_skill = 0
    total_potential = 0
    for player in players:
        total_skill += player.skill
        total_potential += player.potential
    if total_players > 0:
        average_skill = total_skill // total_players
        average_potential = total_potential // total_players
    else:
        average_skill = 0
        average_potential = 0
    signed_cost = 0
    for player in state.signed():
        signed_cost += player.cost
    role_totals = state.role_totals()
    top_role = "-"
    best_value = None
    for role in role_totals:
        value = role_totals[role]
        if best_value is None or value > best_value:
            best_value = value
            top_role = role
        elif value == best_value and role < top_role:
            top_role = role
    return {
        "unsigned": len(state.unsigned()),
        "signed": len(state.signed()),
        "budget": state.budget,
        "avg_skill": average_skill,
        "avg_potential": average_potential,
        "signed_cost": signed_cost,
        "top_role": top_role,
    }


def format_stats(stats):
    return ("STATS " + str(stats["unsigned"]) + " " + str(stats["signed"]) +
            " " + str(stats["budget"]) + " " + str(stats["avg_skill"]) + " " +
            str(stats["avg_potential"]) + " " + str(stats["signed_cost"]) +
            " " + stats["top_role"])


def handle_stats(state, parts):
    if not state.initialized:
        return ["ERR NO_INIT"]
    if len(parts) != 1:
        return ["ERR BAD_ARGS"]
    return [format_stats(compute_stats(state))]
