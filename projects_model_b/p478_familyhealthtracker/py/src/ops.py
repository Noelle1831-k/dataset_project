"""Stateful command operations and family-health policy checks."""
from domain import (METRIC_NAMES, build_appointment, build_member,
                    role_from_text)
from lexer import exact_keys, parse_decimal10, parse_int, valid_id, valid_name
from registry import MAX_MEMBERS


def _typed_field(field, value):
    """Decode one UPDATE value according to its profile field."""
    if field == "name" and valid_name(value):
        return value
    if field == "role":
        return role_from_text(value)
    if field == "weight":
        return parse_decimal10(value, 100, 5000)
    if field == "height":
        return parse_int(value, 30, 250)
    if field == "goal":
        return parse_int(value, 0, 50000)
    return None


class OperationEngine:
    """Executes mutations after validation and journals every change."""

    def __init__(self, repository, journal):
        self.repository = repository
        self.journal = journal

    def register(self, args):
        """Create a complete member profile with initial body metrics."""
        keys = ("id", "name", "age", "role", "weight", "height")
        if not exact_keys(args, keys, ("goal",)):
            return "ERR SYNTAX"
        member_id = args["id"]
        if not valid_id(member_id) or not valid_name(args["name"]):
            return "ERR BAD_ARG"
        age = parse_int(args["age"], 0, 120)
        role = role_from_text(args["role"])
        weight10 = parse_decimal10(args["weight"], 100, 5000)
        height = parse_int(args["height"], 30, 250)
        goal = parse_int(args.get("goal", "8000"), 0, 50000)
        if None in (age, role, weight10, height, goal):
            return "ERR BAD_ARG"
        if self.repository.get_member(member_id) is not None:
            return "ERR DUPLICATE"
        if len(self.repository.members) >= MAX_MEMBERS:
            return "ERR FULL"
        self.journal.record("REGISTER", self.repository.snapshot())
        member = build_member(member_id, args["name"], age, role,
                              weight10, height, goal)
        self.repository.add_member(member)
        return "OK REGISTERED id=%s role=%s" % (member_id, args["role"])

    def update(self, args):
        """Change one validated profile field."""
        if not exact_keys(args, ("id", "field", "value")):
            return "ERR SYNTAX"
        member = self.repository.get_member(args["id"])
        if member is None:
            return "ERR NOT_FOUND"
        value = _typed_field(args["field"], args["value"])
        if value is None:
            return "ERR BAD_ARG"
        self.journal.record("UPDATE", self.repository.snapshot())
        if args["field"] == "weight":
            member.weight10 = value
        elif args["field"] == "height":
            member.height_cm = value
        else:
            setattr(member, args["field"], value)
        return "OK UPDATED id=%s field=%s" % (member.id, args["field"])

    def remove(self, args):
        """Remove a profile and its appointments."""
        if not exact_keys(args, ("id",)):
            return "ERR SYNTAX"
        member = self.repository.get_member(args["id"])
        if member is None:
            return "ERR NOT_FOUND"
        self.journal.record("REMOVE", self.repository.snapshot())
        self.repository.remove_member(member.id)
        return "OK REMOVED id=%s" % member.id

    def log(self, args):
        """Record a vital measurement and refresh current metrics."""
        if not exact_keys(args, ("id", "metric", "value", "day")):
            return "ERR SYNTAX"
        member = self.repository.get_member(args["id"])
        if member is None:
            return "ERR NOT_FOUND"
        metric = args["metric"]
        day = parse_int(args["day"], 1, 365)
        if metric not in METRIC_NAMES or day is None:
            return "ERR BAD_ARG"
        if metric in ("weight", "height"):
            parsed = parse_decimal10(args["value"], 100, 5000) if metric == "weight" else parse_int(args["value"], 30, 250)
        elif metric == "steps":
            parsed = parse_int(args["value"], 0, 50000)
        elif metric == "bp_sys":
            parsed = parse_int(args["value"], 50, 250)
        else:
            parsed = parse_int(args["value"], 30, 150)
        if parsed is None:
            return "ERR BAD_ARG"
        self.journal.record("LOG", self.repository.snapshot())
        if metric == "weight":
            member.weight10 = parsed
        elif metric == "height":
            member.height_cm = parsed
        elif metric == "steps":
            member.steps = parsed
        elif metric == "bp_sys":
            member.bp_sys = parsed
        else:
            member.bp_dia = parsed
        member.logs += 1
        return "OK LOG id=%s metric=%s value=%s day=%d" % (
            member.id, metric, args["value"], day)

    def schedule(self, args):
        """Create an appointment or medication reminder."""
        if not exact_keys(args, ("id", "kind", "day", "title")):
            return "ERR SYNTAX"
        member = self.repository.get_member(args["id"])
        if member is None:
            return "ERR NOT_FOUND"
        if args["kind"] not in ("appt", "med") or not valid_name(args["title"]):
            return "ERR BAD_ARG"
        day = parse_int(args["day"], 1, 365)
        if day is None:
            return "ERR BAD_ARG"
        for row in self.repository.appointments_for(member.id):
            if row.kind == args["kind"] and row.day == day and row.title == args["title"]:
                return "ERR DUPLICATE"
        self.journal.record("SCHEDULE", self.repository.snapshot())
        row = self.repository.schedule(member.id, args["kind"], day, args["title"])
        return "OK SCHEDULED seq=%d id=%s kind=%s day=%d title=%s" % (
            row.seq, member.id, row.kind, row.day, row.title)

    def rollback(self, args):
        """Undo the requested number of journaled mutations."""
        if not exact_keys(args, ("steps",)):
            return "ERR SYNTAX"
        steps = parse_int(args["steps"], 1, 64)
        if steps is None:
            return "ERR BAD_ARG"
        entry = self.journal.undo(steps)
        if entry is None:
            return "ERR EMPTY"
        self.repository.restore(entry["snapshot"])
        return "OK ROLLBACK steps=%d label=%s members=%d" % (
            steps, entry["label"], len(self.repository.members))
