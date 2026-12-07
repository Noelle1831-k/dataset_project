"""Table-driven SocialSkill command router and stdin/stdout loop."""

import sys

import metrics
import search
from journal import JournalLog
from lexer import ProtocolError, parse_int, parse_pairs, tokenize, valid_id
from ops import OperationEngine
from registry import Registry


def handle_command(tokens, engine):
    """Return (output_lines, should_stop) for one tokenized input line."""
    command = tokens[0]
    if command in ("EXIT", "QUIT"):
        if len(tokens) != 1:
            raise ProtocolError("ARGS")
        return [], True
    if command == "REGISTER":
        return engine.register(parse_pairs(tokens[1:], ("id", "name", "focus"))), False
    if command == "PRACTICE":
        return engine.practice(parse_pairs(tokens[1:], ("id", "skill", "points"))), False
    if command == "GOAL":
        return engine.goal(parse_pairs(tokens[1:], ("id", "skill", "target"))), False
    if command == "ROLLBACK":
        return engine.rollback(parse_pairs(tokens[1:], (), ("steps",))), False
    if command == "REPORT":
        args = parse_pairs(tokens[1:], ("id",))
        return metrics.render_report(engine.registry, valid_id(args["id"])), False
    if command == "LEADERBOARD":
        args = parse_pairs(tokens[1:], ("skill",), ("limit",))
        if args["skill"] not in metrics.domain.SKILLS:
            raise ProtocolError("VALUE")
        limit = parse_int(args.get("limit", "5"))
        if limit < 1 or limit > 50:
            raise ProtocolError("RANGE")
        return search.leaderboard(engine.registry, args["skill"], limit), False
    if command == "MATCH":
        args = parse_pairs(tokens[1:], ("id",))
        return search.match_peer(engine.registry, valid_id(args["id"])), False
    raise ProtocolError("CMD")


def run():
    """Consume stdin lines until EOF or a valid exit command."""
    registry = Registry()
    engine = OperationEngine(registry, JournalLog())
    for raw in sys.stdin:
        line = raw.strip()
        if not line:
            continue
        try:
            lines, stop = handle_command(tokenize(line), engine)
            for output in lines:
                print(output)
            if stop:
                break
        except ProtocolError as exc:
            print("ERR %s" % exc.code)


if __name__ == "__main__":
    run()
