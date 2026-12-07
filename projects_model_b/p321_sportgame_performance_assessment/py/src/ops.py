"""Stateful mutation commands, policy checks, and journal integration."""
from domain import FIELDS, field_in_range, make_record, valid_sport, valid_token
from lexer import exact_keys, int_key, parse_args


class OperationEngine:
    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def fail(self, code):
        return False, ["ERR " + code]

    def handle(self, command, tokens):
        args = parse_args(tokens[1:])
        if command == "REGISTER":
            return self.register(args)
        if command == "LOG":
            return self.log(args)
        if command == "UPDATE":
            return self.update(args)
        if command == "REMOVE":
            return self.remove(args)
        if command == "ROLLBACK":
            return self.rollback(args)
        return self.fail("CMD")

    def register(self, args):
        if not exact_keys(args, ("athlete", "sport", "position")):
            return self.fail("SYNTAX")
        athlete, sport, position = args["athlete"], args["sport"], args["position"]
        if not valid_token(athlete) or not valid_token(position) or not valid_sport(sport):
            return self.fail("ARG")
        if self.registry.get_athlete(athlete) is not None:
            return self.fail("DUP_ID")
        self.journal.capture(self.registry)
        from domain import Athlete
        self.registry.add_athlete(Athlete(athlete, sport, position))
        return True, ["OK REGISTER athlete=%s sport=%s position=%s" % (athlete, sport, position)]

    def log(self, args):
        required = ("athlete", "match", "goals", "assists", "minutes", "rating")
        if not exact_keys(args, required):
            return self.fail("SYNTAX")
        values = [int_key(args, key) for key in ("goals", "assists", "minutes", "rating")]
        if any(value is None for value in values):
            return self.fail("ARG")
        athlete, match = args["athlete"], args["match"]
        if not valid_token(athlete) or not valid_token(match):
            return self.fail("ARG")
        if self.registry.get_athlete(athlete) is None:
            return self.fail("NOT_FOUND")
        for field, value in zip(FIELDS, values):
            if not field_in_range(field, value):
                return self.fail("BOUNDS")
        if self.registry.match_exists(athlete, match):
            return self.fail("DUP_MATCH")
        self.journal.capture(self.registry)
        rec = self.registry.next_record_id()
        record = make_record(rec, athlete, match, values[0], values[1], values[2], values[3])
        self.registry.add_record(record)
        return True, ["OK LOG rec=R%d athlete=%s match=%s" % (rec, athlete, match)]

    def update(self, args):
        if not exact_keys(args, ("rec", "field", "value")):
            return self.fail("SYNTAX")
        field = args["field"]
        if field not in FIELDS:
            return self.fail("ARG")
        rec_raw = args["rec"]
        if len(rec_raw) < 2 or rec_raw[0] != "R" or not rec_raw[1:].isdigit():
            return self.fail("ARG")
        rec_id = int(rec_raw[1:])
        value = int_key(args, "value")
        if value is None:
            return self.fail("ARG")
        record = self.registry.get_record(rec_id)
        if record is None:
            return self.fail("NOT_FOUND")
        if not field_in_range(field, value):
            return self.fail("BOUNDS")
        self.journal.capture(self.registry)
        setattr(record, field, value)
        return True, ["OK UPDATE rec=R%d field=%s value=%d" % (rec_id, field, value)]

    def remove(self, args):
        if not exact_keys(args, ("rec",)):
            return self.fail("SYNTAX")
        rec_raw = args["rec"]
        if len(rec_raw) < 2 or rec_raw[0] != "R" or not rec_raw[1:].isdigit():
            return self.fail("ARG")
        rec_id = int(rec_raw[1:])
        record = self.registry.get_record(rec_id)
        if record is None:
            return self.fail("NOT_FOUND")
        self.journal.capture(self.registry)
        self.registry.remove_record(rec_id)
        return True, ["OK REMOVE rec=R%d athlete=%s" % (rec_id, record.athlete)]

    def rollback(self, args):
        if not exact_keys(args, ("steps",)):
            return self.fail("SYNTAX")
        steps = int_key(args, "steps")
        if steps is None:
            return self.fail("ARG")
        code = self.journal.can_undo(steps)
        if code is not None:
            return self.fail(code)
        self.journal.undo(self.registry, steps)
        return True, ["OK ROLLBACK steps=%d history=%d" % (steps, self.journal.depth())]
