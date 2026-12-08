"""Command router and stdin -> stdout session loop."""

import sys

import metrics
import search
from lexer import check_keys, parse_pairs, tokenize
from ops import OperationEngine

EXIT_WORDS = ("EXIT", "QUIT")


def handle_line(text, engine):
    """Dispatch one protocol line; returns (output_lines, should_stop)."""
    tokens = tokenize(text)
    if not tokens:
        return [], False
    command = tokens[0].upper()
    if command in EXIT_WORDS:
        return [], True
    pairs, err = parse_pairs(tokens[1:])
    if err is not None:
        return ["ERR " + err], False
    err = check_keys(command, pairs)
    if err is not None:
        return ["ERR " + err], False
    return route(command, pairs, engine), False


def route(command, pairs, engine):
    """Map a validated command onto its engine handler and formatter."""
    if command == "DEFINE":
        code = engine.define(pairs)
        if code is not None:
            return ["ERR " + code]
        return ["OK DEFINE id=" + pairs["id"]]
    if command == "UPDATE":
        code = engine.update(pairs)
        if code is not None:
            return ["ERR " + code]
        return ["OK UPDATE id=" + pairs["id"]]
    if command == "REMOVE":
        code = engine.remove(pairs)
        if code is not None:
            return ["ERR " + code]
        return ["OK REMOVE id=" + pairs["id"]]
    if command == "ROLLBACK":
        code = engine.rollback(pairs)
        if code is not None:
            return ["ERR " + code]
        return ["OK ROLLBACK steps=%s restored=%d"
                % (pairs["steps"], engine.registry.count())]
    if command == "FILTER":
        crit, err = search.collect_criteria(pairs)
        if err is not None:
            return ["ERR " + err]
        return metrics.format_filter(search.select(engine.registry, crit))
    if command == "LEADERBOARD":
        return route_leaderboard(pairs, engine)
    if command == "REPORT":
        return route_report(pairs, engine)
    return ["ERR SYNTAX"]


def route_leaderboard(pairs, engine):
    """Validate leaderboard arguments and render the ranked block."""
    key, err = search_key(pairs.get("key"), "key")
    if err is not None:
        return ["ERR " + err]
    top, err = top_count(pairs.get("top"))
    if err is not None:
        return ["ERR " + err]
    items = search.top_k(engine.registry, key, top)
    if not items:
        return ["ERR EMPTY"]
    return metrics.format_leaderboard(key, items)


def search_key(raw, table):
    """Decode the ranking key token."""
    from lexer import decode_mode
    if raw is None:
        return None, "SYNTAX"
    value, err = decode_mode(table, raw)
    if err is not None:
        return None, err
    return value.lower(), None


def top_count(raw):
    """Decode the optional top= argument, defaulting to three rows."""
    from lexer import decode_int
    if raw is None:
        return 3, None
    return decode_int("top", raw)


def route_report(pairs, engine):
    """REPORT dispatch across single-texture and whole-registry modes."""
    has_id = "id" in pairs
    has_mode = "mode" in pairs
    if has_id == has_mode:
        return ["ERR ARG"]
    if has_mode:
        from lexer import decode_mode
        value, err = decode_mode("mode", pairs["mode"])
        if err is not None:
            return ["ERR " + err]
        if engine.registry.count() == 0:
            return ["ERR EMPTY"]
        return metrics.format_report_all(engine.registry)
    tex = engine.registry.get(pairs["id"])
    if tex is None:
        return ["ERR NOT_FOUND"]
    return metrics.format_report(tex)


def run_session(stream, out):
    """Read lines until EOF or an explicit exit word."""
    engine = OperationEngine()
    while True:
        line = stream.readline()
        if line == "":
            break
        lines, stop = handle_line(line.rstrip("\r\n"), engine)
        for item in lines:
            out.write(item + "\n")
        if stop:
            break
    return 0


def main():
    """Process entry point."""
    return run_session(sys.stdin, sys.stdout)


if __name__ == "__main__":
    sys.exit(main())
