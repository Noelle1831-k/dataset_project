"""Catalog filtering, stable ranking, and leaderboard selection."""

from domain import (
    EXERCISES,
    goal_rank,
    validate_equipment,
    validate_goal,
    validate_level,
)
from lexer import InputError, decode_int


def filter_catalog(goal_token, level_token, equip_token):
    """Return command lines for exercises matching goal, level, and gear."""
    goal = validate_goal(goal_token)
    level = validate_level(decode_int(level_token, "level"))
    equipment = validate_equipment(decode_int(equip_token, "equip"))
    matches = []
    for exercise in EXERCISES:
        if goal not in exercise.goals:
            continue
        if (exercise.equipment & equipment) != exercise.equipment:
            continue
        if exercise.intensity > level:
            continue
        score = exercise.intensity * 10 + (7 - goal_rank(goal, exercise.muscle)) * 4
        matches.append((-score, exercise.ex_id))
    matches.sort()
    if not matches:
        return ["FILTER 0"]
    ids = ",".join(item[1] for item in matches)
    return ["FILTER " + str(len(matches)) + " " + ids]


def leaderboard(registry, count_token):
    """Render a load-ranked user table with deterministic tie-breaking."""
    limit = decode_int(count_token, "k", 1, 20)
    if registry.count() == 0:
        raise InputError("EMPTY", "users")
    users = sorted(
        registry.users.values(),
        key=lambda user: (-user.total_load, -user.sessions, user.uid),
    )
    shown = users[:limit]
    lines = ["LEADERBOARD " + str(len(shown))]
    rank = 1
    for user in shown:
        lines.append(
            "RANK "
            + str(rank)
            + " "
            + user.uid
            + " "
            + str(user.total_load)
            + " "
            + str(user.sessions)
        )
        rank += 1
    return lines
