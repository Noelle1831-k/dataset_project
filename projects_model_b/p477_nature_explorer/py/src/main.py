"""Command router and stdin -> stdout protocol loop."""

import sys

from registry import Registry
from journal import JournalLog
from ops import OperationEngine
from search import parse_filters, select_observations, rank_species, RANK_KEYS
from metrics import summarize, render_report, render_leaderboard
from lexer import split_line, parse_tokens, to_int
from domain import MAX_LEADERBOARD

KNOWN_COMMANDS = ("SPECIES", "OBSERVE", "UPDATE", "REMOVE", "ROLLBACK",
                  "LEADERBOARD", "REPORT", "EXIT", "QUIT")


def dispatch(engine, command, kv):
    """Route one decoded request; returns (output lines, stop flag)."""
    if command == "SPECIES":
        code, data = engine.register_species(kv)
        if code != "OK":
            return ["ERR " + code], False
        return ["OK SPECIES sid=%s rarity=%d" % (data["sid"], data["rarity"])], False
    if command == "OBSERVE":
        code, data = engine.observe(kv)
        if code != "OK":
            return ["ERR " + code], False
        return ["OK OBSERVE oid=%s points=%d" % (data["oid"], data["points"])], False
    if command == "UPDATE":
        code, data = engine.update(kv)
        if code != "OK":
            return ["ERR " + code], False
        return ["OK UPDATE oid=%s points=%d" % (data["oid"], data["points"])], False
    if command == "REMOVE":
        code, data = engine.remove(kv)
        if code != "OK":
            return ["ERR " + code], False
        return ["OK REMOVE oid=%s" % data["oid"]], False
    if command == "ROLLBACK":
        code, data = engine.rollback(kv)
        if code != "OK":
            return ["ERR " + code], False
        return ["OK ROLLBACK undone=%d depth=%d" % (data["undone"], data["depth"])], False
    if command == "REPORT":
        ok, filters = parse_filters(kv)
        if not ok:
            return ["ERR BAD_ARG"], False
        chosen = select_observations(engine.registry, filters)
        return [render_report(summarize(engine.registry, chosen))], False
    if command == "LEADERBOARD":
        if "n" not in kv:
            return ["ERR BAD_ARG"], False
        ok, limit = to_int(kv["n"], 1, MAX_LEADERBOARD)
        if not ok:
            return ["ERR BAD_ARG"], False
        rest = {key: value for key, value in kv.items() if key != "n"}
        ok, filters = parse_filters(rest, RANK_KEYS)
        if not ok:
            return ["ERR BAD_ARG"], False
        rows = rank_species(engine.registry, limit, filters)
        if not rows:
            return ["ERR EMPTY"], False
        return render_leaderboard(rows), False
    return ["ERR UNKNOWN_CMD"], False


def run_stream(text):
    """Consume raw protocol text and return the produced output lines."""
    engine = OperationEngine(Registry(), JournalLog())
    lines = []
    for raw in text.splitlines():
        stripped = raw.strip()
        if not stripped:
            continue
        tokens = split_line(stripped)
        command = tokens[0]
        if command not in KNOWN_COMMANDS:
            lines.append("ERR UNKNOWN_CMD")
            continue
        if command in ("EXIT", "QUIT"):
            extra = parse_tokens(tokens[1:])
            if extra is not None and not extra:
                break
            lines.append("ERR BAD_ARG")
            continue
        kv = parse_tokens(tokens[1:])
        if kv is None:
            lines.append("ERR SYNTAX")
            continue
        produced, stop = dispatch(engine, command, kv)
        lines.extend(produced)
        if stop:
            break
    return lines


def main():
    """Entry point: read all stdin, emit one line per handled request."""
    lines = run_stream(sys.stdin.read())
    if lines:
        sys.stdout.write("\n".join(lines) + "\n")
    return 0


if __name__ == "__main__":
    sys.exit(main())
