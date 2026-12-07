"""Table-driven stdin/stdout router for the formatter engine."""

import sys

from lexer import (ProtocolError, parse_line, require_keys, parse_int,
                   parse_id, parse_lang, parse_code, GRADES)
from ops import OperationEngine, parse_steps
from metrics import render_format


def handle(command, params, engine):
    """Execute one parsed command and return output lines plus stop flag."""
    if command in ("EXIT", "QUIT"):
        require_keys(params, ())
        return [], True
    if command == "REGISTER":
        require_keys(params, ("id", "lang", "indent", "code"),
                     ("id", "lang", "indent", "code"))
        ident = parse_id(params["id"])
        lang = parse_lang(params["lang"])
        indent = parse_int(params["indent"], 2, 8)
        code = parse_code(params["code"])
        document = engine.register(ident, lang, indent, code)
        return ["OK REGISTER id=%s lang=%s indent=%d rev=%d"
                % (document.ident, document.lang, document.indent,
                   document.revision)], False
    if command == "UPDATE":
        require_keys(params, ("id", "code", "indent"), ("id",))
        if "code" not in params and "indent" not in params:
            raise ProtocolError("ARG")
        ident = parse_id(params["id"])
        code = parse_code(params["code"]) if "code" in params else None
        indent = parse_int(params["indent"], 2, 8) if "indent" in params else None
        document = engine.update(ident, code, indent)
        return ["OK UPDATE id=%s rev=%d" % (document.ident, document.revision)], False
    if command == "FORMAT":
        require_keys(params, ("id",), ("id",))
        document, rendered = engine.format_document(parse_id(params["id"]))
        return render_format(document, rendered), False
    if command == "REMOVE":
        require_keys(params, ("id",), ("id",))
        document = engine.remove(parse_id(params["id"]))
        return ["OK REMOVE id=%s rev=%d" % (document.ident, document.revision)], False
    if command == "ROLLBACK":
        require_keys(params, ("id", "steps"), ("id",))
        steps = parse_steps(params["steps"]) if "steps" in params else 1
        document, applied = engine.rollback(parse_id(params["id"]), steps)
        return ["OK ROLLBACK id=%s rev=%d steps=%d"
                % (document.ident, document.revision, applied)], False
    if command == "LEADERBOARD":
        require_keys(params, ("limit", "lang", "grade"))
        limit = parse_int(params["limit"], 1, 10) if "limit" in params else 3
        lang = parse_lang(params["lang"]) if "lang" in params else None
        grade = params["grade"].upper() if "grade" in params else None
        if grade is not None and grade not in GRADES:
            raise ProtocolError("ARG")
        return engine.leaderboard(limit, lang, grade), False
    raise ProtocolError("UNKNOWN_CMD")


def run(lines):
    """Process an iterable of protocol lines without leaking exceptions."""
    engine = OperationEngine()
    for raw_line in lines:
        if not raw_line.strip():
            continue
        try:
            command, params = parse_line(raw_line)
            output, stop = handle(command, params, engine)
            for line in output:
                print(line)
            if stop:
                break
        except ProtocolError as error:
            print("ERR " + error.code)
        except (ValueError, KeyError):
            print("ERR ARG")


def main():
    """Read all standard input and return a successful process status."""
    run(sys.stdin)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
