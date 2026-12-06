"""Filtering, standings scans, and deterministic top-player rankings."""

try:
    from .ranking import rank_players, rank_teams
    from .store import get_team
except ImportError:
    from ranking import rank_players, rank_teams
    from store import get_team


def query_team(state, team_id):
    team = get_team(state, team_id)
    if team is None:
        return None
    line = (
        f"TEAM id={team.team_id} name={team.name} market={team.market} "
        f"fanbase={team.fanbase} played={team.played} won={team.won} "
        f"drawn={team.drawn} lost={team.lost} gf={team.gf} ga={team.ga} "
        f"gd={team.goal_diff()} points={team.points}"
    )
    return [line]


def query_players(state, team_id, role):
    rows = []
    for player in state.players.values():
        if team_id is not None and player.team_id != team_id:
            continue
        if role is not None and player.role != role:
            continue
        rows.append(player)
    rows.sort(key=lambda p: p.player_id)
    lines = [f"COUNT {len(rows)}"]
    for p in rows:
        lines.append(
            f"PLAYER id={p.player_id} team={p.team_id} name={p.name} "
            f"role={p.role} rating={p.rating} salary={p.salary}"
        )
    return lines


def query_standings(state):
    rows = rank_teams(state)
    lines = [f"STANDINGS {len(rows)}"]
    for index, team in enumerate(rows, 1):
        lines.append(
            f"ROW rank={index} team={team.team_id} name={team.name} "
            f"played={team.played} points={team.points} "
            f"gd={team.goal_diff()} gf={team.gf}"
        )
    return lines


def query_top(state, limit):
    chosen = rank_players(state, limit)
    lines = [f"TOP {len(chosen)}"]
    for index, player in enumerate(chosen, 1):
        lines.append(
            f"RANK {index} id={player.player_id} name={player.name} "
            f"team={player.team_id} rating={player.rating} salary={player.salary}"
        )
    return lines
