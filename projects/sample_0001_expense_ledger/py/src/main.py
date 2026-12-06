import sys
from core import LedgerEngine


def run_cli() -> None:
    engine = LedgerEngine()
    for raw in sys.stdin:
        lines, stop = engine.process_line(raw)
        for line in lines:
            print(line)
        if stop:
            break


if __name__ == "__main__":
    run_cli()
