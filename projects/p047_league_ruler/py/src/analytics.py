"""League-wide integer aggregates and fixed-order report formatting."""

try:
    from .parser import ROLES
    from .ranking import leader
except ImportError:
    from parser import ROLES
    from ranking import leader


def role_summary(state):
    lines = []
    for role in ROLES:
        count = 0
        total = 0
        for player in state.players.values():
            if player.role == role:
                count += 1
                total += player.rating
        average = total // count if count > 0 else 0
        lines.append(f"ROLE {role} count={count} avg={average}")
    return lines


def build_stats(state):
    total_goals = state.goals
    lines = [
        f"STATS teams={len(state.teams)} players={len(state.players)} "
        f"budget={state.budget} wage_bill={state.wage_bill} "
        f"cap={state.wage_cap} matches={state.matches} "
        f"goals={total_goals} revenue={state.revenue}"
    ]
    top = leader(state)
    if top is None:
        lines.append("LEADER team=0 name=NONE points=0 gd=0")
    else:
        lines.append(
            f"LEADER team={top.team_id} name={top.name} "
            f"points={top.points} gd={top.goal_diff()}"
        )
    lines.extend(role_summary(state))
    return lines
