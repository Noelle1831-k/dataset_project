"""ScheduleCompanion entry point: stdin -> stdout line protocol."""

import sys

from core import run_lines


def read_lines(stream):
    return stream.read().split("\n")


def main():
    try:
        data = sys.stdin.read()
    except (OSError, ValueError):
        return 0
    run_lines(read_lines_raw(data))
    return 0


def read_lines_raw(data):
    return data.splitlines()


if __name__ == "__main__":
    sys.exit(main())
