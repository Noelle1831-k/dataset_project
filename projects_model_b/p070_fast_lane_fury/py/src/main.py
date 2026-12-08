"""Stdin-to-stdout racing command loop."""

import sys

from ops import OperationEngine


def run_stream(engine: OperationEngine, stream) -> int:
    """Consume commands until EXIT, QUIT, or EOF; errors never abort."""
    commands = 0
    for raw_line in stream:
        outputs, should_stop = engine.execute(raw_line)
        for line in outputs:
            print(line)
        commands += 1
        if should_stop:
            break
    return commands


def main() -> int:
    """Create one isolated simulation and run the line protocol."""
    engine = OperationEngine()
    run_stream(engine, sys.stdin)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
