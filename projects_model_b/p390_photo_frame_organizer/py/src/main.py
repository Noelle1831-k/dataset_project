"""stdin/stdout table router and the deterministic command loop."""

import sys

from lexer import ParseError, read_command, read_pairs
from ops import OperationEngine


COMMAND_METHODS = {
    "register": "register",
    "update": "update",
    "remove": "remove",
    "filter": "filter",
    "leaderboard": "leaderboard",
    "rollback": "rollback",
    "inspect": "inspect",
}


def dispatch(engine: OperationEngine, command: str,
             pairs: dict[str, str]) -> list[str]:
    """Route a validated command through the operation service table."""
    if command in {"exit", "quit"}:
        if pairs:
            raise ParseError("ARG")
        return []
    method_name = COMMAND_METHODS.get(command)
    if method_name is None:
        raise ParseError("SYNTAX")
    method = getattr(engine, method_name)
    return method(pairs)


def run(lines: list[str]) -> list[str]:
    """Consume all input lines, emitting status or recovered error lines."""
    engine = OperationEngine()
    output: list[str] = []
    for raw in lines:
        if not raw.strip():
            continue
        try:
            tokens = raw.strip().split()
            command = read_command(tokens)
            if command in {"exit", "quit"}:
                if len(tokens) > 1:
                    raise ParseError("ARG")
                break
            pairs = read_pairs(tokens)
            output.extend(dispatch(engine, command, pairs))
        except ParseError as error:
            output.append(f"ERR {error.code}")
        except Exception:
            output.append("ERR ARG")
    return output


def main() -> int:
    """Read the complete stdin stream and print one canonical transcript."""
    text = sys.stdin.read()
    result = run(text.splitlines())
    if result:
        sys.stdout.write("\n".join(result) + "\n")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
