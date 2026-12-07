"""Command router and stdin -> stdout loop for the match engine."""

import sys

import journal
import lexer
import metrics
import ops
import registry
import search


def handle_rollback(tokens, reg, jrn):
    """ROLLBACK accepts `n=K` or a bare integer, defaulting to one step."""
    n = 1
    if len(tokens) > 1:
        return False, ["ERR BAD_ARG"]
    if len(tokens) == 1 and "=" not in tokens[0]:
        value = lexer.parse_int(tokens[0])
        if value is None:
            return False, ["ERR BAD_INT"]
        n = value
    elif tokens:
        pairs, err = lexer.parse_pairs(tokens)
        if err:
            return False, ["ERR " + err]
        bad = lexer.reject_unknown_keys(pairs, ("n",))
        if bad:
            return False, ["ERR " + bad]
        if "n" not in pairs:
            return False, ["ERR MISSING_FIELD"]
        value = lexer.parse_int(pairs["n"])
        if value is None:
            return False, ["ERR BAD_INT"]
        n = value
    if n < 1 or n > 99:
        return False, ["ERR RANGE"]
    err = jrn.rollback(reg, n)
    if err:
        return False, ["ERR " + err]
    return True, ["OK ROLLED_BACK n=%d journal=%d" % (n, jrn.size())]


def handle_report(pairs, reg):
    """REPORT dispatches to the global rollup or a single match dossier."""
    bad = lexer.reject_unknown_keys(pairs, ("scope", "match"))
    if bad:
        return False, ["ERR " + bad]
    scope = pairs.get("scope", "all").lower()
    if scope == "all":
        return metrics.report_all(reg)
    if scope != "match":
        return False, ["ERR BAD_ARG"]
    if "match" not in pairs:
        return False, ["ERR MISSING_FIELD"]
    if not lexer.valid_id(pairs["match"]):
        return False, ["ERR BAD_ARG"]
    match = reg.get(lexer.normalize_id(pairs["match"]))
    if match is None:
        return False, ["ERR NOT_FOUND"]
    return metrics.report_match(reg, match)


ROUTES = {
    "REGISTER": ops.register,
    "RECORD": ops.record,
    "UPDATE": ops.update,
    "REMOVE": ops.remove,
    "FILTER": search.run_filter,
}


def execute(tokens, reg, jrn):
    """Route one tokenised line; returns (should_stop, output_lines)."""
    command = lexer.command_of(tokens)
    if command in ("EXIT", "QUIT"):
        return True, ["BYE"]
    if command == "ROLLBACK":
        ok, lines = handle_rollback(tokens[1:], reg, jrn)
        return False, lines
    handler = ROUTES.get(command)
    if handler is None and command != "REPORT":
        return False, ["ERR UNKNOWN_COMMAND"]
    pairs, err = lexer.parse_pairs(tokens[1:])
    if err:
        return False, ["ERR " + err]
    if command == "REPORT":
        ok, lines = handle_report(pairs, reg)
        return False, lines
    ok, lines = handler(reg, jrn, pairs)
    return False, lines


def run(stream):
    """Consume the whole stream, returning every output line in order."""
    reg = registry.Registry()
    jrn = journal.Journal()
    output = []
    for raw in stream:
        tokens, err = lexer.tokenize(raw)
        if err:
            output.append("ERR " + err)
            continue
        if not tokens:
            continue
        stop, lines = execute(tokens, reg, jrn)
        output.extend(lines)
        if stop:
            break
    return output


def main():
    """CLI entry point: print each rendered line on stdout."""
    lines = run(sys.stdin)
    for line in lines:
        print(line)
    return 0


if __name__ == "__main__":
    sys.exit(main())
