"""Stateful staff operations, validation policy and workload thresholds."""

from domain import clamp, efficiency, load_status, make_employee, ROLES
from lexer import parse_int, valid_id


class OperationEngine:
    """Apply HIRE, ASSIGN, FEEDBACK, TRAIN and ROLLBACK commands."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def apply(self, command, args):
        """Validate and mutate state, returning exactly one response line."""
        if command == "HIRE":
            return self._hire(args)
        if command == "ASSIGN":
            return self._assign(args)
        if command == "FEEDBACK":
            return self._feedback(args)
        if command == "TRAIN":
            return self._train(args)
        return self._rollback(args)

    def _hire(self, args):
        if len(args) != 3:
            return "ERR SYNTAX"
        ident = args[0]
        role = args[1]
        if not valid_id(ident):
            return "ERR ARG"
        if role not in ROLES:
            return "ERR ROLE"
        skill = parse_int(args[2], 0, 100)
        if skill is None:
            return "ERR RANGE"
        if self.registry.get(ident) is not None:
            return "ERR EXISTS"
        self.journal.record(self.registry.snapshot())
        employee = make_employee(ident, role, skill)
        self.registry.add(employee)
        return ("OK HIRE id={} role={} skill={} morale={} load={} eff={}"
                .format(ident, role, skill, employee.morale,
                        employee.load, efficiency(employee)))

    def _assign(self, args):
        if len(args) != 2:
            return "ERR SYNTAX"
        ident = args[0]
        units = parse_int(args[1], 1, 100)
        if not valid_id(ident):
            return "ERR ARG"
        if units is None:
            return "ERR RANGE"
        employee = self.registry.get(ident)
        if employee is None:
            return "ERR NOT_FOUND"
        self.journal.record(self.registry.snapshot())
        employee.load = clamp(employee.load + units, 0, 100)
        return ("OK ASSIGN id={} units={} load={} eff={} status={}"
                .format(ident, units, employee.load,
                        efficiency(employee), load_status(employee)))

    def _feedback(self, args):
        if len(args) != 2:
            return "ERR SYNTAX"
        ident = args[0]
        delta = parse_int(args[1], -20, 20)
        if not valid_id(ident):
            return "ERR ARG"
        if delta is None:
            return "ERR RANGE"
        employee = self.registry.get(ident)
        if employee is None:
            return "ERR NOT_FOUND"
        self.journal.record(self.registry.snapshot())
        employee.morale = clamp(employee.morale + delta, 0, 100)
        return ("OK FEEDBACK id={} delta={} morale={} eff={}"
                .format(ident, delta, employee.morale, efficiency(employee)))

    def _train(self, args):
        if len(args) != 2:
            return "ERR SYNTAX"
        ident = args[0]
        gain = parse_int(args[1], 1, 20)
        if not valid_id(ident):
            return "ERR ARG"
        if gain is None:
            return "ERR RANGE"
        employee = self.registry.get(ident)
        if employee is None:
            return "ERR NOT_FOUND"
        self.journal.record(self.registry.snapshot())
        employee.skill = clamp(employee.skill + gain, 0, 100)
        employee.load = clamp(employee.load + 5, 0, 100)
        return ("OK TRAIN id={} gain={} skill={} load={} eff={}"
                .format(ident, gain, employee.skill,
                        employee.load, efficiency(employee)))

    def _rollback(self, args):
        if len(args) != 1:
            return "ERR SYNTAX"
        steps = parse_int(args[0], 1, 100)
        if steps is None:
            return "ERR RANGE"
        if self.journal.depth() == 0:
            return "ERR EMPTY"
        actual = self.journal.restore(self.registry, steps)
        return ("OK ROLLBACK steps={} restored={} employees={}"
                .format(steps, actual, self.registry.count()))
