"""stdin -> stdout command loop for the deterministic brawler arena."""
import sys

import lexer
from ops import OperationEngine


def run_stream(stream, out):
    """Consume text lines until EOF or an explicit exit command."""
    engine = OperationEngine()
    for raw in stream:
        try:
            parsed = lexer.tokenize_line(raw)
            if parsed is None:
                continue
            if parsed.command in ("EXIT", "QUIT"):
                if parsed.args:
                    raise lexer.CommandError("BAD_ARG", "exit_args")
                break
            lines = engine.execute(parsed)
            for line in lines:
                out.write(line + "\n")
        except lexer.CommandError as exc:
            out.write(f"ERR {exc.code}\n")
        except ValueError:
            out.write("ERR BAD_ARG\n")
    return 0


def main():
    """CLI entry point; invalid input never raises out of the process."""
    return run_stream(sys.stdin, sys.stdout)


if __name__ == "__main__":
    raise SystemExit(main())
