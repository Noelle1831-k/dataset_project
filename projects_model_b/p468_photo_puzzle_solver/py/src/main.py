"""Command router and stdin-to-stdout puzzle session loop."""
import sys

from lexer import decode_category, decode_id, parse_int, tokenize
from metrics import piece_line, rank_line, summary_lines
from ops import OperationEngine
from search import filter_pieces, leaderboard_rows, state_name_allowed


def inspect_command(registry, fields):
    """Route summary, single-piece, and predicate inspection forms."""
    if not fields:
        return summary_lines(registry)
    if set(fields) == {"id"}:
        pid, err = decode_id(fields)
        if err:
            return ["ERR ARG"]
        piece = registry.find(pid)
        return [piece_line(piece)] if piece is not None else ["ERR NOT_FOUND"]
    allowed = {"cat", "state"}
    if not set(fields).issubset(allowed):
        return ["ERR SYNTAX"]
    cat = None
    if "cat" in fields:
        cat, err = decode_category(fields)
        if err:
            return ["ERR ARG"]
    state = fields.get("state")
    if state is not None and not state_name_allowed(state):
        return ["ERR ARG"]
    found = filter_pieces(registry, cat, state)
    return [piece_line(piece) for piece in found] if found else ["NONE"]


def run_session(lines):
    """Consume protocol lines and return all response lines."""
    engine = OperationEngine()
    output = []
    for raw in lines:
        if not raw.strip():
            continue
        command, fields, error = tokenize(raw)
        if error:
            output.append(f"ERR {error}")
            continue
        if command in ("EXIT", "QUIT"):
            break
        handled = engine.handle(command, fields)
        if handled is not None:
            output.extend(handled)
        elif command == "INSPECT":
            output.extend(inspect_command(engine.registry, fields))
        elif command == "LEADERBOARD":
            if set(fields) != {"n"}:
                output.append("ERR SYNTAX")
                continue
            limit = parse_int(fields.get("n"), 1, 100)
            if limit is None:
                output.append("ERR ARG")
            elif engine.registry.size() == 0:
                output.append("ERR EMPTY")
            else:
                rows = leaderboard_rows(engine.registry, limit)
                output.extend(rank_line(pos, row) for pos, row in enumerate(rows, 1))
        else:
            output.append("ERR SYNTAX")
    return output


def main():
    """Read the whole protocol stream and print one response per command."""
    result = run_session(sys.stdin.read().splitlines())
    if result:
        sys.stdout.write("\n".join(result) + "\n")


if __name__ == "__main__":
    main()
