"""Stateful profile, exercise, plan, and logging operations with policies."""

from domain import build_exercise, build_profile
from lexer import ParseError, as_int, require_keys
import search


class DomainError(Exception):
    """A well-formed command rejected by a state or domain rule."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def _carry_totals(target, source):
    """Copy cumulative training aggregates onto a fresh profile object."""
    if source is None:
        return
    target.sessions = source.sessions
    target.points = source.points
    target.total_minutes = source.total_minutes
    target.total_reps = source.total_reps
    target.total_effort = source.total_effort
    target.effort_hist = list(source.effort_hist)
    target.muscle_points = dict(source.muscle_points)


def register(registry, journal, args):
    """Create a profile or update its preferences without erasing history."""
    require_keys(args, ("user", "goal", "level", "equipment", "minutes"))
    fresh = build_profile(args)
    old = registry.get_profile(fresh.user)
    journal.record_profile(old, fresh.user)
    _carry_totals(fresh, old)
    registry.upsert_profile(fresh)
    return ["OK REGISTER user={} goal={} level={} minutes={}".format(
        fresh.user, fresh.goal, fresh.level, fresh.minutes)]


def add_exercise(registry, journal, args):
    """Validate and append one unique exercise to the library."""
    require_keys(args, ("ex", "name", "muscle", "equipment", "level",
                        "minutes", "intensity"))
    exercise = build_exercise(args)
    if registry.get_exercise(exercise.ex) is not None:
        raise DomainError("DUPLICATE")
    journal.record_library(registry.exercise_count())
    registry.add_exercise(exercise)
    return ["OK ADDEX ex={} muscle={} equipment={} level={} minutes={} intensity={}".format(
        exercise.ex, exercise.muscle, exercise.equipment,
        exercise.level, exercise.minutes, exercise.intensity)]


def plan(registry, args):
    """Generate the ranked workout plan for a registered profile."""
    require_keys(args, ("user",))
    profile = registry.get_profile(args["user"])
    if profile is None:
        raise DomainError("NOT_FOUND")
    items, total_minutes, total_score = search.build_plan(registry, profile)
    if not items:
        raise DomainError("NO_MATCH")
    lines = ["PLAN user={} goal={} minutes={} count={} score={}".format(
        profile.user, profile.goal, total_minutes, len(items), total_score)]
    for slot, exercise, score in items:
        lines.append("ITEM slot={} ex={} muscle={} minutes={} intensity={} score={}".format(
            slot, exercise.ex, exercise.muscle, exercise.minutes,
            exercise.intensity, score))
    return lines


def log_session(registry, journal, args):
    """Record a completed exercise and update cumulative training totals."""
    require_keys(args, ("user", "ex", "reps", "effort"))
    reps = as_int(args, "reps", 1, 100)
    effort = as_int(args, "effort", 1, 5)
    profile = registry.get_profile(args["user"])
    exercise = registry.get_exercise(args["ex"])
    if profile is None or exercise is None:
        raise DomainError("NOT_FOUND")
    points = (exercise.intensity * 10 + reps) * effort // 5
    journal.record_profile(profile, profile.user)
    previous_points = profile.points
    profile.sessions += 1
    profile.points += points
    profile.total_minutes += exercise.minutes
    profile.total_reps += reps
    profile.total_effort += effort
    profile.effort_hist[effort] += 1
    profile.muscle_points[exercise.muscle] += points
    lines = ["OK LOG user={} ex={} points={} sessions={} total_points={}".format(
        profile.user, exercise.ex, points, profile.sessions, profile.points)]
    if points >= 40:
        lines.append("ALERT user={} code=HIGH_EFFORT value={}".format(profile.user, points))
    if previous_points < 500 <= profile.points:
        lines.append("ALERT user={} code=MILESTONE value={}".format(profile.user, profile.points))
    return lines
