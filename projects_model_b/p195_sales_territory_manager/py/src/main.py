"""Line-protocol command router and stdin/stdout loop."""

import sys

from lexer import split_tokens, parse_uint, parse_kv, parse_enum
from registry import Registry
from journal import Journal
from ops import OperationEngine, OpsError
from search import parse_filter, select
from metrics import render_filter, leaderboard


def handle_leaderboard(args, registry):
    """Parse leaderboard arguments, aggregate and return rendered lines."""
    if not args:
        return ["ERR SYNTAX"]
    limit = parse_uint(args[0])
    if limit is None or limit < 1 or limit > 100:
        return ["ERR ARG"]
    region = None
    metric = "score"
    seen = set()
    for token in args[1:]:
        pair = parse_kv(token)
        if pair is None:
            return ["ERR ARG"]
        key, value = pair
        if key in seen or key not in ("region", "metric"):
            return ["ERR ARG"]
        seen.add(key)
        if key == "region":
            from lexer import normalize_region
            region = normalize_region(value)
            if region is None:
                return ["ERR ARG"]
        else:
            metric = parse_enum(value, ("score", "actual", "potential"))
            if metric is None:
                return ["ERR ARG"]
    pool = []
    for territory in registry.all_territories():
        if territory.status == "active" and (region is None or territory.region == region):
            pool.append(territory)
    return leaderboard(pool, limit, metric)


def handle_update(args, engine):
    """Parse update assignments and invoke the operation engine."""
    if len(args) < 2:
        return "ERR SYNTAX"
    changes = []
    seen = set()
    for token in args[1:]:
        pair = parse_kv(token)
        if pair is None or pair[0] in seen:
            return "ERR ARG"
        seen.add(pair[0])
        changes.append(pair)
    try:
        return engine.update(args[0], changes)
    except OpsError as error:
        return "ERR " + error.code


def dispatch(line, registry, engine):
    """Route one non-empty protocol line to its command handler."""
    parts = split_tokens(line)
    if not parts:
        return None, False
    command = parts[0].upper()
    args = parts[1:]
    if command in ("EXIT", "QUIT"):
        return None, True
    if command == "REGISTER":
        if len(args) != 4:
            return "ERR SYNTAX", False
        try:
            return engine.register(*args), False
        except OpsError as error:
            return "ERR " + error.code, False
    if command == "ASSIGN":
        if len(args) != 5:
            return "ERR SYNTAX", False
        try:
            return engine.assign(*args), False
        except OpsError as error:
            return "ERR " + error.code, False
    if command == "UPDATE":
        return handle_update(args, engine), False
    if command == "REMOVE":
        if len(args) != 1:
            return "ERR SYNTAX", False
        try:
            return engine.remove(args[0]), False
        except OpsError as error:
            return "ERR " + error.code, False
    if command == "ROLLBACK":
        if len(args) != 1:
            return "ERR SYNTAX", False
        steps = parse_uint(args[0])
        if steps is None or steps > 1000:
            return "ERR ARG", False
        try:
            return engine.rollback(steps), False
        except OpsError as error:
            return "ERR " + error.code, False
    if command == "FILTER":
        try:
            spec = parse_filter(args)
        except ValueError:
            return "ERR ARG", False
        rows = select(registry.all_territories(), spec)
        return "\n".join(render_filter(rows)), False
    if command == "LEADERBOARD":
        return "\n".join(handle_leaderboard(args, registry)), False
    return "ERR UNKNOWN", False


def run(stream):
    """Consume commands until EOF or an explicit exit command."""
    registry = Registry()
    journal = Journal()
    engine = OperationEngine(registry, journal)
    for raw in stream:
        line = raw.strip()
        if not line:
            continue
        try:
            output, stop = dispatch(line, registry, engine)
        except Exception:
            output, stop = "ERR ARG", False
        if output is not None:
            print(output)
        if stop:
            break
    return 0


if __name__ == "__main__":
    sys.exit(run(sys.stdin))
