"""Deterministic team ratings, match power and multi-key ranking."""

from parser import ROLE_WEIGHT
from store import CAPACITY


def group_mean(state, roles):
    """Weighted mean skill over the given roles; 0 when the group is empty."""
    total = 0
    weight = 0
    for athlete in state["roster"]:
        if athlete["role"] in roles:
            w = ROLE_WEIGHT[athlete["role"]]
            total += athlete["skill"] * w
            weight += w
    if weight == 0:
        return 0
    return total // weight


def attack_rating(state):
    return group_mean(state, ("FWD", "MID"))


def defense_rating(state):
    return group_mean(state, ("DEF", "GK"))


def athlete_rating(athlete):
    """Ranking metric: skill dominates, experience breaks near-ties."""
    return athlete["skill"] * 3 + athlete["matches"] * 2


def rank_key(athlete):
    """Descending rating, descending skill, ascending id."""
    return (-athlete_rating(athlete), -athlete["skill"], athlete["id"])


def ranked_athletes(state, limit):
    """Stable multi-key sort, truncated to `limit` entries."""
    ordered = sorted(state["roster"], key=rank_key)
    if limit > CAPACITY:
        limit = CAPACITY
    result = []
    index = 0
    while index < len(ordered) and index < limit:
        result.append(ordered[index])
        index += 1
    return result


def rank_lines(state, limit):
    lines = []
    position = 1
    for athlete in ranked_athletes(state, limit):
        lines.append(
            "RANK %d %d %s %d"
            % (position, athlete["id"], athlete["name"], athlete_rating(athlete))
        )
        position += 1
    lines.append("END %d" % (position - 1))
    return lines


def top_rating(state):
    best = 0
    for athlete in state["roster"]:
        value = athlete_rating(athlete)
        if value > best:
            best = value
    return best
