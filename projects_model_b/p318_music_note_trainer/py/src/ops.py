"""Stateful trainer operations: registration, scoring and level policy."""

from domain import (LEVEL_UP_STREAK, MAX_LEVEL, accuracy_bp, build_exercise,
                    expected_answer, mode_label)
from lexer import LexError

LEVEL_STREAK_GATE = 3
ANSWER_MAX = 12


class OperationEngine:
    """Binds a registry and a journal into command-level operations."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def register(self, eid, mode, level, seed):
        if self.registry.has(eid):
            raise LexError("DUPLICATE")
        exercise = build_exercise(eid, mode, level, seed)
        self.registry.add(exercise)
        self.journal.record_create(eid)
        return ["OK REGISTER eid=%s mode=%s level=%d items=%d"
                % (eid, mode_label(mode), level, 4 + level)]

    def answer(self, eid, value, latency):
        exercise = self.registry.get(eid)
        if exercise is None:
            raise LexError("NOT_FOUND")
        q = exercise.attempts
        expected = expected_answer(exercise, q)
        snapshot = exercise.clone()
        latency_size = self.registry.latency_count()
        hit = 1 if value == expected else 0
        exercise.attempts += 1
        exercise.latency_total += latency
        if hit:
            exercise.correct += 1
            exercise.streak += 1
            if exercise.streak > exercise.best_streak:
                exercise.best_streak = exercise.streak
            self.apply_level_policy(exercise)
        else:
            exercise.streak = 0
        self.registry.record_latency(latency)
        self.journal.record_answer(eid, snapshot, latency_size)
        return ["OK ANSWER eid=%s q=%d expected=%d value=%d correct=%d "
                "accuracy_bp=%d streak=%d level=%d"
                % (eid, q, expected, value, hit,
                   accuracy_bp(exercise.correct, exercise.attempts),
                   exercise.streak, exercise.level)]

    def apply_level_policy(self, exercise):
        """Promote a hot streak once, capped at the maximum level."""
        if exercise.streak < LEVEL_STREAK_GATE:
            return False
        if exercise.level >= MAX_LEVEL:
            return False
        exercise.level += 1
        exercise.streak = 0
        exercise.level_ups += 1
        return True

    def rollback(self, steps):
        if self.journal.length() == 0:
            raise LexError("JOURNAL")
        if steps > self.journal.length():
            raise LexError("JOURNAL")
        reverted = self.journal.replay_rollback(self.registry, steps)
        return ["OK ROLLBACK reverted=%d remaining=%d"
                % (reverted, self.journal.length())]
