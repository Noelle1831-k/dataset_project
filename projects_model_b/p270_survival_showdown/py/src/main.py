"""stdin-to-stdout command loop and terminal command handling."""
import sys

from domain import current_wave
from lexer import tokenize
from ops import OperationEngine


def goodbye(engine):
    """Build the terminal BYE line for initialized or empty runs."""
    if not engine.initialized:
        return "BYE score=0 kills=0 wave=0 tick=0"
    return "BYE score=%d kills=%d wave=%d tick=%d" % (
        engine.score, engine.kills,
        current_wave(engine.player, engine.kills), engine.tick)


def run(text):
    """Process all input lines and return the exact output line list."""
    engine = OperationEngine()
    lines = []
    for raw in text.splitlines():
        command, tokens, error = tokenize(raw)
        if command is None and error is None:
            continue
        if error:
            lines.append("ERR " + error)
            continue
        if command in ("EXIT", "QUIT"):
            if tokens:
                lines.append("ERR BAD_ARG")
                continue
            lines.append(goodbye(engine))
            break
        if command is None:
            continue
        _, output = engine.handle(command, tokens)
        lines.extend(output)
    return lines


def main():
    """Read the complete protocol stream and emit canonical text."""
    data = sys.stdin.read()
    lines = run(data)
    if lines:
        sys.stdout.write("\n".join(lines) + "\n")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
