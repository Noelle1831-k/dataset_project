"""NoteConnect stdin-to-stdout command router."""

import sys

from domain import MAX_DEPTH, MAX_SCORE, MAX_TOP
from journal import Journal
from lexer import LexError, command_name, parse_uint, require_arity, tokenize, valid_name
from metrics import render_report
from ops import OperationEngine, failure
from registry import Registry
from search import filter_notes, traverse


def valid_id(token):
    """Identifiers are shorter than titles and tags."""
    return valid_name(token, 16)


def handle(engine, tokens):
    """Route one tokenized command and return output lines or an error."""
    command = command_name(tokens)
    if command == "ADD":
        require_arity(tokens, 5)
        if not (valid_id(tokens[1]) and valid_name(tokens[2]) and valid_name(tokens[3])):
            return failure("BAD_ARG")
        score = parse_uint(tokens[4], 0, MAX_SCORE)
        result = engine.add(tokens[1], tokens[2], tokens[3], score)
    elif command == "LINK":
        require_arity(tokens, 3)
        if not (valid_id(tokens[1]) and valid_id(tokens[2])):
            return failure("BAD_ARG")
        result = engine.link(tokens[1], tokens[2])
    elif command == "UPDATE":
        require_arity(tokens, 4)
        if not valid_id(tokens[1]) or not valid_name(tokens[2]):
            return failure("BAD_ARG")
        score = parse_uint(tokens[3], 0, MAX_SCORE)
        result = engine.update(tokens[1], tokens[2], score)
    elif command == "REMOVE":
        require_arity(tokens, 2)
        if not valid_id(tokens[1]):
            return failure("BAD_ARG")
        result = engine.remove(tokens[1])
    elif command == "ROLLBACK":
        require_arity(tokens, 2)
        steps = parse_uint(tokens[1], 1, 10000)
        result = engine.rollback(steps)
    elif command == "CONNECT":
        require_arity(tokens, 3)
        if not valid_id(tokens[1]):
            return failure("BAD_ARG")
        depth = parse_uint(tokens[2], 0, MAX_DEPTH)
        if not engine.registry.has(tokens[1]):
            return failure("NOT_FOUND")
        nodes, edges, levels = traverse(engine.registry, tokens[1], depth)
        lines = [f"OK CONNECT {tokens[1]}", f"NETWORK nodes={nodes} edges={edges}"]
        for level, ids in levels:
            lines.append(f"LEVEL {level} " + " ".join(ids))
        return type("R", (), {"ok": True, "code": "", "lines": lines})()
    elif command == "REPORT":
        require_arity(tokens, 4)
        if not valid_name(tokens[1]):
            return failure("BAD_ARG")
        minimum = parse_uint(tokens[2], 0, MAX_SCORE)
        limit = parse_uint(tokens[3], 1, MAX_TOP)
        selected = filter_notes(engine.registry, tokens[1], minimum)
        lines = [f"OK REPORT count={len(selected)}"] + render_report(selected, limit)
        return type("R", (), {"ok": True, "code": "", "lines": lines})()
    else:
        return failure("UNKNOWN")

    if not result.ok:
        return result
    return result


def run(stream):
    """Consume protocol lines until EOF or a terminal command."""
    engine = OperationEngine(Registry(), Journal())
    for raw_line in stream:
        line = raw_line.strip()
        if not line:
            continue
        if line.upper() in ("EXIT", "QUIT"):
            break
        try:
            tokens = tokenize(line)
            result = handle(engine, tokens)
        except LexError as error:
            result = failure(error.code)
        if result.code:
            print(f"ERR {result.code}")
        else:
            for output_line in result.lines:
                print(output_line)


def main():
    """Program entry point."""
    run(sys.stdin)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
