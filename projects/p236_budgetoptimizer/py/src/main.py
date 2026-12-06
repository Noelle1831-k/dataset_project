"""BudgetOptimizer CLI entry: reads stdin line protocol, writes stdout."""
import sys
from core import Engine


def main():
    eng = Engine()
    buf = sys.stdin.read()
    for raw in buf.split('\n'):
        line = raw.strip()
        if not line:
            continue
        toks = line.split()
        if toks[0] == 'QUIT':
            break
        res = eng.run(line)
        if res is not None:
            print(res)


if __name__ == '__main__':
    main()
