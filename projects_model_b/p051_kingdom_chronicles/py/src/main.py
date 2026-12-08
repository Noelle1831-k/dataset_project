"""Table-driven command router and the stdin -> stdout session loop."""
import sys

from domain import MAX_TROOPS, parse_territory
from journal import Journal, JournalError
from lexer import (LexError, decode_asset, decode_house, decode_id, decode_int,
                   is_command_word, pair_map, require_keys, split_line,
                   split_pairs)
from metrics import format_assets, format_kingdom, global_report
from ops import OperationEngine, OperationError
from registry import Registry
from search import KEY_FIELDS, SearchError, leaderboard

MAX_RESOURCE = 1000000


def handle_found(engine, mapping):
    """FOUND id= house= gold= grain= — creates one realm."""
    require_keys(mapping, ("id", "house", "gold", "grain"),
                 ("id", "house", "gold", "grain"))
    return engine.found(decode_id(mapping["id"]), decode_house(mapping["house"]),
                        decode_int(mapping["gold"], 0, MAX_RESOURCE),
                        decode_int(mapping["grain"], 0, MAX_RESOURCE))


def handle_develop(engine, mapping):
    """DEVELOP id= asset= — one construction step."""
    require_keys(mapping, ("id", "asset"), ("id", "asset"))
    return engine.develop(decode_id(mapping["id"]), decode_asset(mapping["asset"]))


def handle_recruit(engine, mapping):
    """RECRUIT id= troops= — buys troops with gold and grain."""
    require_keys(mapping, ("id", "troops"), ("id", "troops"))
    return engine.recruit(decode_id(mapping["id"]),
                          decode_int(mapping["troops"], 1, MAX_TROOPS))


def handle_march(engine, mapping):
    """MARCH id= target=Tk troops= — resolves one battle deterministically."""
    require_keys(mapping, ("id", "target", "troops"), ("id", "target", "troops"))
    kid = decode_id(mapping["id"])
    troops = decode_int(mapping["troops"], 1, MAX_TROOPS)
    try:
        index, territory = parse_territory(mapping["target"])
    except ValueError:
        raise LexError("RANGE")
    return engine.march(kid, index, territory, troops)


def handle_rollback(registry, journal, mapping):
    """ROLLBACK steps= — replays snapshots backwards."""
    require_keys(mapping, ("steps",), ("steps",))
    steps = decode_int(mapping["steps"], 1, MAX_RESOURCE)
    restored, turn = journal.rollback(registry, steps)
    return ["OK ROLLBACK restored=%d turn=%d" % (restored, turn)]


def handle_rank(registry, mapping):
    """RANK k= [by=] [min=] [max=] — filtered top-K leaderboard."""
    require_keys(mapping, ("k",), ("k", "by", "min", "max"))
    k = decode_int(mapping["k"], 1, 1000)
    field = mapping.get("by", "score").lower()
    if field not in KEY_FIELDS:
        raise LexError("RANGE")
    low = decode_int(mapping.get("min", "0"), 0, MAX_RESOURCE)
    high = decode_int(mapping.get("max", "1000000000"), 0, 1000000000)
    if low > high:
        raise LexError("RANGE")
    return leaderboard(registry, field, k, low, high)


def handle_report(registry, journal, mapping):
    """REPORT [id=] — a single realm sheet or the global distribution."""
    require_keys(mapping, (), ("id",))
    if "id" in mapping:
        kingdom = registry.get(decode_id(mapping["id"]))
        if kingdom is None:
            raise OperationError("NOT_FOUND")
        return [format_kingdom(kingdom), format_assets(kingdom)]
    scores = [item.score() for item in registry.all()]
    return global_report(registry, journal, scores)


def dispatch(engine, registry, journal, line):
    """Decode one raw line and route it to its handler; returns (lines, stop)."""
    words = split_line(line)
    if not words:
        return [], False
    command = words[0]
    if not is_command_word(command):
        raise LexError("SYNTAX")
    command = command.upper()
    if command in ("EXIT", "QUIT"):
        if len(words) > 1:
            raise LexError("SYNTAX")
        return [], True
    mapping = pair_map(split_pairs(words[1:]))
    if command == "FOUND":
        return handle_found(engine, mapping), False
    if command == "DEVELOP":
        return handle_develop(engine, mapping), False
    if command == "RECRUIT":
        return handle_recruit(engine, mapping), False
    if command == "MARCH":
        return handle_march(engine, mapping), False
    if command == "ROLLBACK":
        return handle_rollback(registry, journal, mapping), False
    if command == "RANK":
        return handle_rank(registry, mapping), False
    if command == "REPORT":
        return handle_report(registry, journal, mapping), False
    raise LexError("SYNTAX")


def run(lines):
    """Drive a full session from an iterable of raw input lines."""
    registry = Registry()
    journal = Journal()
    engine = OperationEngine(registry, journal)
    output = []
    for raw in lines:
        try:
            result, stop = dispatch(engine, registry, journal, raw)
        except (LexError, OperationError, JournalError, SearchError) as exc:
            output.append("ERR %s" % exc.code)
            continue
        output.extend(result)
        if stop:
            break
    return output


def main():
    """Read stdin to EOF and emit every canonical output line."""
    for line in run(sys.stdin.read().splitlines()):
        print(line)
    return 0


if __name__ == "__main__":
    sys.exit(main())
