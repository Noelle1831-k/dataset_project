import sys
from lexer import ProtocolError, tokenize, decode_id, to_int
from registry import Registry
from journal import JournalLog
from ops import OperationEngine
from search import parse_metric
from metrics import report_lines, leaderboard_lines

METRICS = ("mean", "max", "edge", "area", "checksum")


def dispatch(engine, registry, cmd, args):
    """Route one validated command to its domain operation."""
    if cmd == "CREATE":
        return engine.create(args)
    if cmd == "BRUSH":
        return engine.brush(args)
    if cmd == "NOISE":
        return engine.noise(args)
    if cmd == "BLEND":
        return engine.blend(args)
    if cmd == "ROLLBACK":
        return engine.rollback(args)
    if cmd == "REPORT":
        texture = registry.get(decode_id(args[0]))
        return report_lines(texture, engine.journal.depth(texture))
    if cmd == "LEADERBOARD":
        metric = parse_metric(args[0], METRICS)
        if metric is None:
            raise ProtocolError("ARG")
        limit = to_int(args[1], 1, 20)
        return leaderboard_lines(registry.all(), metric, limit)
    return None


def main():
    registry = Registry()
    journal = JournalLog()
    engine = OperationEngine(registry, journal)
    for raw in sys.stdin:
        line = raw.strip()
        if not line:
            continue
        try:
            parsed = tokenize(line)
            if parsed is None:
                continue
            cmd, args = parsed
            if cmd in ("EXIT", "QUIT"):
                print("BYE")
                return 0
            lines = dispatch(engine, registry, cmd, args)
            for item in lines:
                print(item)
        except ProtocolError as error:
            print("ERR {}".format(error.code))
        except Exception:
            print("ERR INTERNAL")
    return 0


if __name__ == "__main__":
    sys.exit(main())
