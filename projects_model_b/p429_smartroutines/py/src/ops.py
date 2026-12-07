"""Stateful operations: policy gates, session scoring and rollback triggers."""

from domain import (DomainError, LogEntry, build_exercise, build_log_args,
                    build_profile, build_routine, build_update)
from lexer import in_range, parse_id, parse_int
from metrics import (render_filter, render_leaderboard, render_report,
                     score_for, summarize)
from search import filter_exercises, leaderboard_rows


class OperationEngine:
    """Applies validated commands to the registry and journal."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def apply_add(self, args):
        exercise = build_exercise(args)
        if exercise.ex_id in self.registry.exercises:
            raise DomainError("DUP")
        self.journal.record()
        total = self.registry.add_exercise(exercise)
        return ["OK ADD id=%s total=%d" % (exercise.ex_id, total)]

    def apply_update(self, args):
        ex_id, minutes, intensity, equip = build_update(args)
        if ex_id not in self.registry.exercises:
            raise DomainError("NOTFOUND")
        self.journal.record()
        saved = self.registry.update_exercise(ex_id, minutes, intensity, equip)
        return ["OK UPDATE id=%s minutes=%d intensity=%d"
                % (saved.ex_id, saved.minutes, saved.intensity)]

    def apply_profile(self, args):
        profile = build_profile(args)
        self.journal.record()
        self.registry.put_profile(profile)
        return ["OK PROFILE uid=%s level=%d goal=%s budget=%d"
                % (profile.uid, profile.level, profile.goal, profile.minutes)]

    def apply_gen(self, args):
        uid = parse_id(args[0])
        rid = parse_id(args[1])
        if uid is None or rid is None:
            raise DomainError("TYPE")
        profile = self.registry.get_profile(uid)
        if rid in self.registry.routines:
            raise DomainError("DUP")
        routine = build_routine(rid, profile, list(self.registry.exercises.values()))
        self.journal.record()
        self.registry.add_routine(routine)
        return ["OK GEN rid=%s uid=%s entries=%d minutes=%d load=%d focus=%s"
                % (routine.rid, routine.uid, len(routine.entries),
                   routine.minutes, routine.load, routine.focus)]

    def apply_filter(self, args):
        return render_filter(filter_exercises(self.registry, args))

    def apply_log(self, args):
        uid, rid, minutes, effort = build_log_args(args)
        profile = self.registry.get_profile(uid)
        routine = self.registry.get_routine(rid)
        if routine.uid != uid:
            raise DomainError("MISMATCH")
        score = score_for(minutes, effort, routine.minutes)
        self.journal.record()
        self.registry.add_log(LogEntry(uid, rid, minutes, effort, score))
        return ["OK LOG uid=%s rid=%s score=%d total=%d"
                % (uid, rid, score, self.registry.log_count())]

    def apply_report(self, args):
        uid = parse_id(args[0])
        if uid is None:
            raise DomainError("TYPE")
        return [render_report(summarize(self.registry, uid))]

    def apply_leaderboard(self, args):
        k, rows = leaderboard_rows(self.registry, args)
        return render_leaderboard(k, rows)

    def apply_rollback(self, args):
        steps, ok = parse_int(args[0])
        if not ok:
            raise DomainError("TYPE")
        if not in_range(steps, 1, 50):
            raise DomainError("RANGE")
        if not self.journal.can_undo(steps):
            raise DomainError("RANGE")
        remaining = self.journal.undo(steps)
        return ["OK ROLLBACK restored=%d depth=%d" % (steps, remaining)]
