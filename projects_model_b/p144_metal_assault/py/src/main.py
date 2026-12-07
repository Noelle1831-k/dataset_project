"""Protocol router and stdin-to-stdout loop."""
import sys

from domain import ACTIVE
from lexer import parse_int, parse_options, role_value, split_tokens, valid_id
from metrics import report_lines
from ops import OperationEngine
from search import filter_units


def fail(code):
    """Emit the canonical error response in a one-item list."""
    return ["ERR " + code]


def handle_init(engine, tokens):
    """Parse INIT and reset the mission state."""
    capacity = 64
    if len(tokens) == 1:
        capacity = 64
    elif len(tokens) == 2:
        if "=" not in tokens[1]:
            value, code = parse_int(tokens[1], 1, 512)
            if code:
                return fail(code)
            capacity = value
        else:
            fields, code = parse_options([tokens[1]], ("capacity",))
            if code:
                return fail(code)
            value, code = parse_int(fields["capacity"], 1, 512)
            if code:
                return fail(code)
            capacity = value
    else:
        return fail("SYNTAX")
    return engine.init(capacity)


def handle_register(engine, tokens):
    """Validate positional registration fields before mutation."""
    if len(tokens) != 5:
        return fail("SYNTAX")
    eid, role_text, hp_text, atk_text = tokens[1:]
    if not valid_id(eid):
        return fail("BAD_ID")
    role = role_value(role_text)
    if role is None:
        return fail("BAD_ROLE")
    hp, code = parse_int(hp_text, 1, 1000)
    if code:
        return fail(code)
    atk, code = parse_int(atk_text, 1, 500)
    if code:
        return fail(code)
    ok, code, lines = engine.register(eid, role, hp, atk)
    return lines if ok else fail(code)


def handle_engage(engine, tokens):
    """Validate identifiers and strike power for ENGAGE."""
    if len(tokens) != 4:
        return fail("SYNTAX")
    attacker, target = tokens[1], tokens[2]
    if not valid_id(attacker) or not valid_id(target):
        return fail("BAD_ID")
    power, code = parse_int(tokens[3], 0, 500)
    if code:
        return fail(code)
    ok, code, lines = engine.engage(attacker, target, power)
    return lines if ok else fail(code)


def handle_report(engine, tokens):
    """Parse REPORT selectors and render the filtered leaderboard."""
    fields, code = parse_options(tokens[1:], ("role", "top"))
    if code:
        return fail(code)
    role = None
    if "role" in fields:
        role = role_value(fields["role"])
        if role is None:
            return fail("BAD_ROLE")
    top = 3
    if "top" in fields:
        top, code = parse_int(fields["top"], 0, 10)
        if code:
            return fail(code)
    selected = filter_units(engine.repo.ordered(), role=role, status=None)
    return report_lines(selected, top)


def dispatch(engine, line):
    """Route one protocol line, returning output, stop flag and error."""
    tokens = split_tokens(line)
    if not tokens:
        return [], False, None
    command = tokens[0].upper()
    if command == "QUIT" or command == "EXIT":
        return [], True, None
    if command == "INIT":
        return handle_init(engine, tokens), False, None
    if command == "REGISTER":
        return handle_register(engine, tokens), False, None
    if command == "ENGAGE":
        return handle_engage(engine, tokens), False, None
    if command == "REMOVE":
        if len(tokens) != 2 or not valid_id(tokens[1]):
            return fail("SYNTAX" if len(tokens) != 2 else "BAD_ID"), False, None
        ok, code, lines = engine.remove(tokens[1])
        return lines if ok else fail(code), False, None
    if command == "ROLLBACK":
        if len(tokens) != 2:
            return fail("SYNTAX"), False, None
        steps, code = parse_int(tokens[1], 1, 128)
        if code:
            return fail(code), False, None
        return engine.rollback(steps), False, None
    if command == "REPORT":
        return handle_report(engine, tokens), False, None
    return fail("UNKNOWN_CMD"), False, None


def main():
    """Run the deterministic line-protocol engine until EOF."""
    engine = OperationEngine()
    for raw in sys.stdin:
        lines, stop, _ = dispatch(engine, raw)
        for line in lines:
            print(line)
        if stop:
            break
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
