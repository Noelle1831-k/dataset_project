"""Integer statistical rollups and canonical report formatters."""

from lexer import TokenError, require_args, validate_team
from domain import metric_value


def average_possession(team):
    if team.matches == 0:
        return 0
    return team.possession_sum // team.matches


def shot_accuracy_bp(team):
    if team.shots == 0:
        return 0
    return team.goals * 10000 // team.shots


def _report_line(team):
    return ("REPORT team=%s league=%s matches=%d wins=%d draws=%d losses=%d "
            "goals=%d assists=%d shots=%d points=%d poss_avg=%d acc_bp=%d last=%s") % (
        team.name, team.league, team.matches, team.wins, team.draws, team.losses,
        team.goals, team.assists, team.shots, team.points,
        average_possession(team), shot_accuracy_bp(team), team.last)


def report(registry, args):
    allowed = ("team", "vs")
    require_args(args, ("team",))
    for key in args:
        if key not in allowed:
            raise TokenError("ARG", key)
    name = validate_team(args["team"])
    team = registry.get(name)
    if team is None:
        raise TokenError("NOT_FOUND", "team=" + name)
    lines = [_report_line(team)]
    if "vs" not in args:
        return lines
    other_name = validate_team(args["vs"])
    other = registry.get(other_name)
    if other is None:
        raise TokenError("NOT_FOUND", "team=" + other_name)
    left = (team.points, team.goals, average_possession(team), shot_accuracy_bp(team))
    right = (other.points, other.goals, average_possession(other), shot_accuracy_bp(other))
    if left > right:
        leader = team.name
    elif right > left:
        leader = other.name
    else:
        leader = "TIE"
    lines.append("COMPARE team=%s vs=%s points=%d:%d goals=%d:%d poss_avg=%d:%d "
                 "acc_bp=%d:%d leader=%s" % (
                     team.name, other.name, team.points, other.points,
                     team.goals, other.goals, left[2], right[2],
                     left[3], right[3], leader))
    return lines


def metric_summary(registry, metric):
    total = 0
    for team in registry.teams.values():
        total += metric_value(team, metric)
    return total
