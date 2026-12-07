"""Line-protocol dispatcher for the Virus Protector engine."""

import sys
from analytics import summarize
from history import History
from mutations import Mutations
from parser import (
    is_valid_id,
    is_valid_name,
    parse_int,
    parse_limit,
    parse_severity,
    parse_size,
    parse_status,
    tokenize,
)
from query import audit
from store import Store


def execute(tokens, store, history, mutations):
    command = tokens[0]
    size = len(tokens)
    if command == "SCAN":
        if size != 5:
            return ["ERR SYNTAX"]
        ident, name = tokens[1], tokens[2]
        if not is_valid_id(ident):
            return ["ERR ID"]
        if not is_valid_name(name):
            return ["ERR NAME"]
        severity = parse_severity(tokens[3])
        if severity is None:
            return ["ERR SEVERITY"]
        file_size = parse_size(tokens[4])
        if file_size is None:
            return ["ERR SIZE"]
        return [mutations.scan(ident, name, severity, file_size)]
    if command == "UPDATE":
        if size != 4:
            return ["ERR SYNTAX"]
        ident = tokens[1]
        if not is_valid_id(ident):
            return ["ERR ID"]
        severity = parse_severity(tokens[2])
        if severity is None:
            return ["ERR SEVERITY"]
        file_size = parse_size(tokens[3])
        if file_size is None:
            return ["ERR SIZE"]
        return [mutations.update(ident, severity, file_size)]
    if command == "ISOLATE" or command == "PURGE":
        if size != 2:
            return ["ERR SYNTAX"]
        ident = tokens[1]
        if not is_valid_id(ident):
            return ["ERR ID"]
        if command == "ISOLATE":
            return [mutations.isolate(ident)]
        return [mutations.purge(ident)]
    if command == "UNDO":
        if size > 2:
            return ["ERR SYNTAX"]
        count = 1
        if size == 2:
            ok, value = parse_int(tokens[1])
            if not ok or value < 1 or value > 100:
                return ["ERR UNDO_RANGE"]
            count = value
        return [mutations.undo(count)]
    if command == "AUDIT":
        if size < 2 or size > 3:
            return ["ERR SYNTAX"]
        status = parse_status(tokens[1])
        if status is None:
            return ["ERR STATUS"]
        limit = 20
        if size == 3:
            parsed = parse_limit(tokens[2])
            if parsed is None:
                return ["ERR LIMIT"]
            limit = parsed
        return audit(store, status, limit)
    if command == "STATS":
        if size != 1:
            return ["ERR SYNTAX"]
        return [summarize(store)]
    return ["ERR SYNTAX"]


def main():
    store = Store()
    history = History()
    mutations = Mutations(store, history)
    for raw in sys.stdin:
        line = raw.strip()
        if len(line) == 0:
            continue
        if line == "QUIT":
            break
        tokens = tokenize(line)
        for output in execute(tokens, store, history, mutations):
            print(output)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
