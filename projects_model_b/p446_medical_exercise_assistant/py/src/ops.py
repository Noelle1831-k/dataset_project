"""Stateful commands, policy checks and mutation orchestration."""

from domain import ALERT_ADHERENCE, ALERT_COMPLETION, ALERT_PAIN
from domain import Enrollment, Session, Status, make_exercise, session_status
from lexer import parse_int, read_id, require_keys
import metrics


class OperationEngine:
    """Applies validated mutations to a registry and journals each change."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def _commit(self, action):
        self.journal.record(self.registry)
        return action()

    def define(self, args):
        """DEFINE a catalog exercise."""
        bad = require_keys(args, ("ex", "condition", "level", "reps", "hold",
                                  "impact", "name"),
                          ("ex", "condition", "level", "reps", "hold", "impact"))
        if bad:
            return bad
        ex_id, err = read_id(args, "ex")
        condition, err2 = read_id(args, "condition")
        if err or err2:
            return err or err2
        level, e1 = parse_int(args, "level", True, 0, 1, 5)
        reps, e2 = parse_int(args, "reps", True, 0, 1, 50)
        hold, e3 = parse_int(args, "hold", True, 0, 0, 60)
        impact, e4 = parse_int(args, "impact", True, 0, 0, 100)
        if e1 or e2 or e3 or e4:
            return e1 or e2 or e3 or e4
        name, err3 = read_id(args, "name", False)
        if err3:
            return err3
        if self.registry.get_exercise(ex_id) is not None:
            return "ERR DUPLICATE"
        item = make_exercise(ex_id, name, condition, level, reps, hold, impact)
        if item is None:
            return "ERR ARG"
        self._commit(lambda: self.registry.add_exercise(item))
        return "OK DEFINED ex=" + ex_id

    def enroll(self, args):
        """ENROLL a patient onto exactly one active exercise plan."""
        bad = require_keys(args, ("patient", "ex", "days", "goal"),
                          ("patient", "ex", "days", "goal"))
        if bad:
            return bad
        patient, err1 = read_id(args, "patient")
        ex_id, err2 = read_id(args, "ex")
        days, err3 = parse_int(args, "days", True, 0, 1, 90)
        goal, err4 = parse_int(args, "goal", True, 0, 1, 50)
        if err1 or err2 or err3 or err4:
            return err1 or err2 or err3 or err4
        if self.registry.get_exercise(ex_id) is None:
            return "ERR NOT_FOUND"
        if self.registry.get_plan(patient) is not None:
            return "ERR STATE"
        plan = Enrollment(patient, ex_id, days, goal)
        self._commit(lambda: self.registry.add_plan(plan))
        return "OK ENROLLED patient=" + patient + " ex=" + ex_id

    def log(self, args):
        """LOG one session and enforce plan identity."""
        bad = require_keys(args, ("patient", "ex", "reps", "pain", "adherence"),
                          ("patient", "ex", "reps", "pain", "adherence"))
        if bad:
            return bad
        patient, err1 = read_id(args, "patient")
        ex_id, err2 = read_id(args, "ex")
        reps, err3 = parse_int(args, "reps", True, 0, 0, 200)
        pain, err4 = parse_int(args, "pain", True, 0, 0, 10)
        adherence, err5 = parse_int(args, "adherence", True, 0, 0, 100)
        if err1 or err2 or err3 or err4 or err5:
            return err1 or err2 or err3 or err4 or err5
        plan = self.registry.get_plan(patient)
        if plan is None:
            return "ERR NOT_FOUND"
        if plan.ex_id != ex_id:
            return "ERR STATE"
        item = Session(patient, ex_id, reps, pain, adherence)
        if session_status(reps, pain, adherence) == Status.BAD_ARG:
            return "ERR ARG"
        self._commit(lambda: self.registry.add_session(item))
        count = len(self.registry.sessions_for(patient))
        return "OK LOGGED patient=" + patient + " sessions=" + str(count)

    def alerts_for(self, patient):
        """Policy thresholds converted into alert codes."""
        stats = metrics.summarize(self.registry, patient)
        if stats is None:
            return []
        codes = []
        if stats["pain_tenths"] >= 70:
            codes.append(ALERT_PAIN)
        if stats["adherence"] < 60:
            codes.append(ALERT_ADHERENCE)
        if stats["completion"] < 50:
            codes.append(ALERT_COMPLETION)
        return codes
