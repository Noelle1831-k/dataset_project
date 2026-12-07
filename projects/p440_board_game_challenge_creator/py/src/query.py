"""Read-only projections and predicate-filtered scans."""

from parser import ParseError


def info_line(challenge):
    return "CHALLENGE %s %s %d %d %d %s %d %d %d %d" % (
        challenge["id"], challenge["name"], challenge["minp"], challenge["maxp"],
        challenge["difficulty"], challenge["mode"], challenge["target"],
        challenge["budget"], len(challenge["mission_order"]), len(challenge["play_order"]),
    )


def mission_lines(challenge, required_only=False):
    lines = []
    for mid in challenge["mission_order"]:
        mission = challenge["missions"][mid]
        if required_only and mission["required"] == 0:
            continue
        lines.append("MISSION %s %d %d %d" % (
            mid, mission["points"], mission["cost"], mission["required"]))
    return lines


def play_line(play):
    return "PLAY %s %d %d %d %d %d %d %d" % (
        play["pid"], play["raw"], play["bonus"], play["total"], play["extra"],
        play["mission_cost"], play["spend"], play["valid"])


def select_plays(challenge, view):
    if view in ("PLAYS", "INFO"):
        selected = list(challenge["play_order"])
    elif view == "VALID":
        selected = [pid for pid in challenge["play_order"] if challenge["plays"][pid]["valid"] == 1]
    elif view == "INVALID":
        selected = [pid for pid in challenge["play_order"] if challenge["plays"][pid]["valid"] == 0]
    else:
        raise ParseError("BAD_ARGS")
    return selected


def answer(challenge, view):
    if view == "INFO":
        return [info_line(challenge)]
    if view == "MISSIONS":
        return mission_lines(challenge)
    if view in ("PLAYS", "VALID", "INVALID"):
        selected = select_plays(challenge, view)
        return [play_line(challenge["plays"][pid]) for pid in selected]
    raise ParseError("BAD_ARGS")

