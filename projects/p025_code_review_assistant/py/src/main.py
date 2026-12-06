"""Line-protocol driver for the code review assistant."""

import sys

from algo import words
from core import Engine, EngineError, dispatch


def is_blank(line):
    for ch in line:
        if ch not in " \t\r\n\x0b\x0c":
            return False
    return True


def run_text(engine, raw):
    out = []
    for line in raw.split("\n"):
        if is_blank(line):
            continue
        parts = words(line)
        if parts[0].upper() == "QUIT":
            break
        try:
            out.extend(dispatch(engine, line.strip()))
        except EngineError as err:
            out.append(f"ERR {err.code}")
        except Exception:
            out.append("ERR SYNTAX")
    return out


def main():
    data = sys.stdin.read()
    engine = Engine()
    lines = run_text(engine, data)
    for line in lines:
        print(line)


if __name__ == "__main__":
    main()
