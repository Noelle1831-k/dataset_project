"""CyberDefender CLI entry point."""

import sys

from core import run
from models import Store


def main():
    store = Store()
    for raw in sys.stdin:
        line = raw.strip()
        if not line:
            continue
        if line == "QUIT":
            break
        res = run(store, line)
        if res is not None:
            print(res)
    return 0


if __name__ == "__main__":
    sys.exit(main())
