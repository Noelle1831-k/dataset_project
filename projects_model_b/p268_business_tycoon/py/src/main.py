"""Business Tycoon stdin-to-stdout command router and CLI loop."""

import sys

from domain import CompanyState, ensure_initialized, make_employee, validate_capital
from journal import JournalLog
from lexer import LexError, decode_fields, parse_choice, parse_id, parse_int, require_fields, split_line
from metrics import report_lines
from ops import OperationEngine, OperationError
from registry import EmployeeRegistry
from search import SORT_KEYS
from domain import ROLES


class TycoonCLI:
    """Owns one deterministic company session."""

    def __init__(self):
        self.state = CompanyState()
        self.journal = JournalLog()
        self.registry = EmployeeRegistry(self.state.employees)
        self.engine = OperationEngine(self.journal)

    def handle(self, raw):
        """Handle one input line; return output lines and a stop flag."""
        decoded = split_line(raw)
        if decoded is None:
            return [], False
        command, tokens = decoded
        fields = decode_fields(tokens)
        if command == "INIT":
            require_fields(fields, ("capital",))
            capital = validate_capital(fields["capital"])
            self.state = CompanyState()
            self.state.reset(capital)
            self.journal.clear()
            self.registry = EmployeeRegistry(self.state.employees)
            return ["OK INIT capital={} turn=0 staff=0".format(capital)], False
        if command == "HIRE":
            require_fields(fields, ("id", "role", "skill", "salary"))
            employee = make_employee(
                fields["id"], fields["role"], fields["skill"], fields["salary"]
            )
            return [self.engine.hire(self.state, self.registry, employee)], False
        if command == "UPDATE":
            require_fields(fields, ("id",), ("skill", "salary"))
            employee_id = parse_id(fields["id"])
            skill = parse_int(fields["skill"], 0, 100) if "skill" in fields else None
            salary = parse_int(fields["salary"], 0, 100000) if "salary" in fields else None
            line = self.engine.update(self.state, self.registry, employee_id, skill, salary)
            return [line], False
        if command == "REMOVE":
            require_fields(fields, ("id",))
            line = self.engine.remove(self.state, self.registry, parse_id(fields["id"]))
            return [line], False
        if command == "STEP":
            require_fields(fields, ("demand", "price", "marketing"))
            demand = parse_int(fields["demand"], 0, 100000)
            price = parse_int(fields["price"], 0, 10000)
            marketing = parse_int(fields["marketing"], 0, 1000000)
            return self.engine.step(self.state, self.registry, demand, price, marketing), False
        if command == "ROLLBACK":
            require_fields(fields, ("steps",))
            steps = parse_int(fields["steps"], 1, JournalLog.LIMIT)
            self.state = self.journal.rollback(steps)
            self.registry = EmployeeRegistry(self.state.employees)
            line = "OK ROLLBACK steps={} turn={} capital={} staff={}".format(
                steps, self.state.turn, self.state.capital, self.registry.count()
            )
            return [line], False
        if command == "REPORT":
            ensure_initialized(self.state)
            require_fields(fields, (), ("role", "sort", "top"))
            role = parse_choice(fields["role"], ROLES) if "role" in fields else None
            sort_key = fields.get("sort", "skill")
            if sort_key not in SORT_KEYS:
                raise LexError("ARG")
            top = parse_int(fields["top"], 1, 20) if "top" in fields else 20
            capacity = self.engine.capacity(self.registry.all())
            return report_lines(self.state, self.registry, capacity, role, sort_key, top), False
        if command in ("EXIT", "QUIT"):
            if tokens:
                return ["ERR ARG"], False
            return [], True
        return ["ERR UNKNOWN"], False

    def run(self):
        """Consume stdin line by line until EOF or an explicit exit."""
        for raw in sys.stdin:
            try:
                lines, stop = self.handle(raw)
            except (LexError, OperationError) as error:
                lines, stop = ["ERR {}".format(error.code)], False
            for line in lines:
                print(line)
            if stop:
                break
        return 0


def main():
    """Process entry point."""
    return TycoonCLI().run()


if __name__ == "__main__":
    raise SystemExit(main())
