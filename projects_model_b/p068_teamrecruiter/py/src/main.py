"""TeamRecruiter stdin/stdout router and deterministic command loop."""
import sys
from domain import ORDERS, ROLE_ANY, SORT_KEYS, normalise_role
from journal import JournalLog
from lexer import decode_optional_int, parse_request, reject_unknown
from metrics import MetricsCalculator
from ops import OperationEngine
from registry import Registry
from search import shortlist


def handle_shortlist(engine, pairs):
    """Decode optional filters, rank candidates and render the result table."""
    error = reject_unknown(pairs, ("role", "min_skill", "sort", "order", "limit"))
    if error is not None:
        return [error]
    role_text = pairs.get("role", ROLE_ANY)
    if role_text.upper() == ROLE_ANY:
        role = ROLE_ANY
    else:
        role = normalise_role(role_text)
        if role is None:
            return ["ERR ROLE"]
    minimum, error = decode_optional_int(pairs, "min_skill", 0, 99, 0)
    if error is not None:
        return [error]
    key = pairs.get("sort", "score")
    if key not in SORT_KEYS:
        return ["ERR SORT"]
    order = pairs.get("order", "desc")
    if order not in ORDERS:
        return ["ERR ORDER"]
    limit, error = decode_optional_int(pairs, "limit", 0, 100, 3)
    if error is not None:
        return [error]
    ranked = shortlist(engine.registry.all_players(), role, minimum, key, order, limit)
    lines = ["OK SHORTLIST count=%d" % len(ranked)]
    for player in ranked:
        lines.append(
            "PLAYER id=%s name=%s role=%s age=%d skill=%d potential=%d fee=%d score=%d"
            % (player["id"], player["name"], player["role"], player["age"],
               player["skill"], player["potential"], player["fee"], player["score"])
        )
    return lines


def handle_report(engine, pairs):
    """Require an empty argument map, then emit the aggregate roster audit."""
    if pairs:
        return ["ERR UNKNOWN_ARG"]
    if not engine.initialized:
        return ["ERR NO_INIT"]
    calculator = MetricsCalculator()
    summary = calculator.calculate(engine.registry.all_players())
    return [calculator.render(summary, engine.budget, engine.slots)]


def handle_command(engine, command, pairs):
    """Route one parsed command and report whether the loop should stop."""
    if command in ("EXIT", "QUIT"):
        if pairs:
            return ["ERR UNKNOWN_ARG"], False
        return [], True
    if command == "REPORT":
        return handle_report(engine, pairs), False
    if not engine.initialized:
        if command in ("SIGN", "TRAIN", "RELEASE", "ROLLBACK", "SHORTLIST"):
            return ["ERR NO_INIT"], False
    if command == "INIT":
        return engine.init(pairs), False
    if command == "SIGN":
        return engine.sign(pairs), False
    if command == "TRAIN":
        return engine.train(pairs), False
    if command == "RELEASE":
        return engine.release(pairs), False
    if command == "ROLLBACK":
        return engine.rollback(pairs), False
    if command == "SHORTLIST":
        return handle_shortlist(engine, pairs), False
    return ["ERR UNKNOWN_CMD"], False


def run_stream(lines):
    """Execute protocol lines, returning 0 after EOF, EXIT or QUIT."""
    engine = OperationEngine(Registry(), JournalLog())
    for raw in lines:
        if not raw.strip():
            continue
        command, pairs, error = parse_request(raw.rstrip("\n"))
        if command is None:
            continue
        if error is not None:
            print(error)
            continue
        output, stop = handle_command(engine, command, pairs)
        for line in output:
            print(line)
        if stop:
            break
    return 0


def main():
    """Read all commands from standard input and exit cleanly."""
    return run_stream(sys.stdin)


if __name__ == "__main__":
    raise SystemExit(main())
