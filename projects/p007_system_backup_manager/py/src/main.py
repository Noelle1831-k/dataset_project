"""System Backup Manager line-protocol CLI (stdin -> stdout)."""
import sys
from core import Engine


def run(lines, engine):
    for raw in lines:
        line = raw.rstrip("\r\n")
        if not line.strip():
            continue
        tokens = line.split()
        if tokens and tokens[0].upper() == "QUIT":
            break
        result = engine.handle(line)
        if result is not None:
            print(result)


def main():
    engine = Engine()
    data = sys.stdin.read()
    run(data.splitlines(), engine)
    return 0


if __name__ == "__main__":
    sys.exit(main())
