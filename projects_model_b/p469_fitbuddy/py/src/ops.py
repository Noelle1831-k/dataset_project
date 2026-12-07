"""Stateful registration, workout logging, and plan synthesis."""

from domain import (
    ALERT_LOAD,
    EXERCISES,
    build_user,
    exercise_by_id,
    goal_rank,
    load_for,
)
from journal import JournalLog
from lexer import InputError, decode_int, decode_uid
from registry import UserRegistry


class OperationEngine:
    """Coordinates registry mutations with their journal snapshots."""

    def __init__(self):
        self.registry = UserRegistry()
        self.journal = JournalLog()

    def register(self, uid_token, goal_token, level_token, equip_token):
        uid = decode_uid(uid_token)
        level = decode_int(level_token, "level")
        equipment = decode_int(equip_token, "equip")
        user = build_user(uid, goal_token, level, equipment)
        self.registry.add(user)
        self.journal.record("REGISTER", uid, None)
        return ["OK REGISTER " + uid]

    def log(self, uid_token, ex_token, minute_token, rpe_token):
        uid = decode_uid(uid_token)
        user = self.registry.get(uid)
        ex_id = ex_token.upper()
        exercise = exercise_by_id(ex_id)
        if exercise is None:
            raise InputError("NOT_FOUND", ex_id)
        minutes = decode_int(minute_token, "minutes", 1, 180)
        rpe = decode_int(rpe_token, "rpe", 1, 10)
        load = load_for(exercise, minutes, rpe)
        self.journal.record("LOG", uid, user)
        user.total_load += load
        user.sessions += 1
        user.entries.append((ex_id, minutes, rpe, load, exercise.muscle))
        lines = ["OK LOG " + uid + " " + str(load)]
        if load >= ALERT_LOAD:
            lines.append("ALERT HIGH_LOAD " + uid + " " + str(load))
        return lines

    def plan(self, uid_token):
        uid = decode_uid(uid_token)
        user = self.registry.get(uid)
        maximum = min(5, user.level + 1)
        target = min(5, user.level + 1)
        choices = []
        for exercise in EXERCISES:
            if user.goal not in exercise.goals:
                continue
            if (exercise.equipment & user.equipment) != exercise.equipment:
                continue
            if exercise.intensity > maximum:
                continue
            score = 40 - abs(exercise.intensity - target) * 5
            score += (7 - goal_rank(user.goal, exercise.muscle)) * 4
            choices.append((-score, exercise.ex_id, exercise))
        choices.sort(key=lambda item: (item[0], item[1]))
        if not choices:
            raise InputError("EMPTY", "plan")
        selected = []
        muscles = set()
        for _, _, exercise in choices:
            if exercise.muscle not in muscles:
                selected.append(exercise)
                muscles.add(exercise.muscle)
            if len(selected) == 4:
                break
        if len(selected) < 4:
            for _, _, exercise in choices:
                if exercise not in selected:
                    selected.append(exercise)
                if len(selected) == 4:
                    break
        sets = 2 + (1 if user.level >= 3 else 0) + (1 if user.level >= 5 else 0)
        if user.goal == "WL":
            reps = 10 + (5 - user.level) * 2
        elif user.goal == "MG":
            reps = 6 + user.level * 2
        else:
            reps = 12 + user.level * 3
        lines = ["PLAN " + uid + " " + str(len(selected))]
        for exercise in selected:
            lines.append("ITEM " + exercise.ex_id + " " + str(sets) + " " + str(reps))
        return lines
