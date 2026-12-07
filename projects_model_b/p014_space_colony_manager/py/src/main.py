"""Command table, error rendering and stdin-to-stdout protocol loop."""
import sys

from domain import GameError
from lexer import ParseError, decode_line
from metrics import render_report
from ops import OperationEngine
from search import filter_structures

MUTATING = ("INIT", "BUILD", "UPGRADE", "STEP", "ROLLBACK")
QUERY = ("FILTER", "REPORT")
EXITS = ("EXIT", "QUIT")


def render_error(error):
    """Render every recoverable protocol failure as one ERR line."""
    if isinstance(error, ParseError):
        return "ERR %s" % error.message
    if error.detail:
        return "ERR %s %s" % (error.code, error.detail)
    return "ERR %s" % error.code


def dispatch(engine, command, args):
    """Route one decoded command; return output lines or exit marker."""
    if command in EXITS:
        for key in args:
            raise GameError("ARG", "key=" + key)
        return None
    if command == "INIT":
        return engine.init_colony(args)
    if command == "BUILD":
        return engine.build(args)
    if command == "UPGRADE":
        return engine.upgrade(args)
    if command == "STEP":
        return engine.step(args)
    if command == "ROLLBACK":
        return engine.rollback(args)
    if command in QUERY:
        for key in args:
            if command == "REPORT":
                raise GameError("ARG", "key=" + key)
        if engine.state is None:
            raise GameError("STATE", "init_required")
        if command == "FILTER":
            return filter_structures(engine.registry.items,
                                     engine.state.planet, args)
        return render_report(engine.state, engine.registry, engine.journal)
    raise GameError("COMMAND", "cmd=" + command.lower())


def run():
    """Consume all protocol lines and emit deterministic responses."""
    engine = OperationEngine()
    for raw in sys.stdin.read().splitlines():
        try:
            decoded = decode_line(raw)
            if decoded is None:
                continue
            command, args = decoded
            lines = dispatch(engine, command, args)
            if lines is None:
                break
            for line in lines:
                print(line)
        except (ParseError, GameError) as error:
            print(render_error(error))
    return 0


if __name__ == "__main__":
    sys.exit(run())
