"""Stateful training operations and all mutating command policies."""
import lexer
import domain
from domain import PENDING, COMPLETED
from journal import replay_athlete


class OperationEngine:
    """Apply protocol commands to one repository and journal."""

    def __init__(self, repository, journal):
        self.repository = repository
        self.journal = journal

    def init(self, fields):
        """Create an athlete profile with enum and identifier checks."""
        error = lexer.require_fields(
            fields, ("athlete", "sport", "equipment")
        )
        if error:
            return error, None
        athlete_id = fields["athlete"]
        if not domain.valid_athlete_id(athlete_id):
            return "ARG", None
        sport, error = lexer.decode_enum(fields, "sport", domain.SPORTS)
        if error:
            return error, None
        equipment, error = lexer.decode_enum(
            fields, "equipment", domain.EQUIPMENT
        )
        if error:
            return error, None
        athlete = domain.build_athlete(athlete_id, sport, equipment)
        if not self.repository.add_athlete(athlete):
            return "DUP", None
        line = "OK INIT athlete=%s sport=%s equipment=%s" % (
            athlete_id, sport, equipment
        )
        return None, line

    def plan(self, fields):
        """Validate a plan request and issue a pending session."""
        error = lexer.require_fields(
            fields, ("athlete", "goal", "readiness", "minutes")
        )
        if error:
            return error, None
        athlete = self.repository.get_athlete(fields["athlete"])
        if athlete is None:
            return "NOT_FOUND", None
        goal, error = lexer.decode_enum(fields, "goal", domain.GOALS)
        if error:
            return error, None
        readiness, error = lexer.decode_int(fields, "readiness", 0, 100)
        if error:
            return error, None
        minutes, error = lexer.decode_int(fields, "minutes", 10, 240)
        if error:
            return error, None
        plan_id = self.repository.issue_plan_id()
        if plan_id is None:
            return "CAP", None
        plan = domain.build_plan(
            plan_id, athlete.athlete_id, goal, readiness, minutes,
            athlete.equipment
        )
        self.repository.add_plan(plan)
        line = (
            "OK PLAN id=%s athlete=%s goal=%s sets=%d reps=%d target=%d"
            % (plan_id, athlete.athlete_id, goal, plan.sets, plan.reps,
               plan.target)
        )
        return None, line

    def complete(self, fields):
        """Score a pending plan and append its rollback snapshot."""
        error = lexer.require_fields(
            fields, ("athlete", "session", "effort")
        )
        if error:
            return error, None
        athlete = self.repository.get_athlete(fields["athlete"])
        if athlete is None:
            return "NOT_FOUND", None
        plan = self.repository.get_plan(fields["session"])
        if plan is None or plan.athlete_id != athlete.athlete_id:
            return "NOT_FOUND", None
        if plan.status != PENDING:
            return "STATE", None
        effort, error = lexer.decode_int(fields, "effort", 0, 100)
        if error:
            return error, None
        if not self.journal.record(athlete, plan.plan_id):
            return "CAP", None
        quality = 50 + effort // 2
        score = plan.target * quality // 100 + plan.sets * plan.reps // 4
        athlete.total += score
        athlete.fatigue = min(100, athlete.fatigue + 3 + effort // 20)
        athlete.completed += 1
        plan.score = score
        plan.status = COMPLETED
        line = (
            "OK COMPLETE athlete=%s session=%s score=%d total=%d fatigue=%d"
            % (athlete.athlete_id, plan.plan_id, score, athlete.total,
               athlete.fatigue)
        )
        return None, line

    def rollback(self, fields):
        """Replay completed-session snapshots and reopen those plans."""
        error = lexer.require_fields(fields, ("athlete", "steps"))
        if error:
            return error, None
        athlete = self.repository.get_athlete(fields["athlete"])
        if athlete is None:
            return "NOT_FOUND", None
        steps, error = lexer.decode_int(fields, "steps", 1, 10)
        if error:
            return error, None
        snapshots = self.journal.take_last(athlete.athlete_id, steps)
        if not snapshots:
            return "EMPTY", None
        replay_athlete(athlete, snapshots, self.repository)
        line = (
            "OK ROLLBACK athlete=%s restored=%d total=%d fatigue=%d"
            % (athlete.athlete_id, len(snapshots), athlete.total,
               athlete.fatigue)
        )
        return None, line

    def inspect(self, fields):
        """Inspect either an athlete profile or one session."""
        error = lexer.require_fields(fields, (), ("athlete", "session"))
        if error:
            return error, None
        if len(fields) != 1:
            return "ARG", None
        if "athlete" in fields:
            athlete = self.repository.get_athlete(fields["athlete"])
            if athlete is None:
                return "NOT_FOUND", None
            pending = self.repository.pending_count(athlete.athlete_id)
            line = (
                "OK INSPECT athlete=%s sport=%s equipment=%s total=%d "
                "fatigue=%d completed=%d pending=%d"
                % (athlete.athlete_id, athlete.sport, athlete.equipment,
                   athlete.total, athlete.fatigue, athlete.completed, pending)
            )
            return None, line
        plan = self.repository.get_plan(fields["session"])
        if plan is None:
            return "NOT_FOUND", None
        line = (
            "OK INSPECT session=%s athlete=%s goal=%s status=%s score=%d"
            % (plan.plan_id, plan.athlete_id, plan.goal, plan.status,
               plan.score)
        )
        return None, line
