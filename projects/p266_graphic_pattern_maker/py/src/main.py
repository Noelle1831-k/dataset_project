"""Command router and stdin to stdout execution loop."""

import sys

from parser import (
    parse_int,
    parse_uint,
    parse_cells,
    require_arity,
)
from store import (
    PatternLibrary,
    make_canvas,
    make_pattern,
)
from history import History
from mutations import apply_pattern, fill_rect
from query import pixel_value
from analytics import stats_lines


class Engine:
    def __init__(self):
        self.canvas = None
        self.library = PatternLibrary()
        self.history = History()

    def cmd_init(self, tokens):
        if not require_arity(tokens, 3):
            return ["ERR ARGS"]
        ok_w, width = parse_uint(tokens[1])
        ok_h, height = parse_uint(tokens[2])
        if not ok_w or not ok_h:
            return ["ERR ARGS"]
        canvas = make_canvas(width, height)
        if canvas is None:
            return ["ERR INIT"]
        self.canvas = canvas
        self.history.clear()
        return ["OK"]

    def cmd_def(self, tokens):
        if not require_arity(tokens, 5):
            return ["ERR ARGS"]
        ok_w, width = parse_uint(tokens[2])
        ok_h, height = parse_uint(tokens[3])
        if not ok_w or not ok_h:
            return ["ERR ARGS"]
        cells = parse_cells(tokens[4], width * height)
        if cells is None:
            return ["ERR DEF"]
        pattern = make_pattern(tokens[1], width, height, cells)
        if pattern is None:
            return ["ERR DEF"]
        if not self.library.add(pattern):
            return ["ERR DEF"]
        return ["OK"]

    def cmd_apply(self, tokens):
        if not require_arity(tokens, 7):
            return ["ERR ARGS"]
        nums = []
        for index in range(2, 7):
            ok, value = parse_int(tokens[index])
            if not ok:
                return ["ERR ARGS"]
            nums.append(value)
        err = apply_pattern(
            self.canvas,
            self.library,
            self.history,
            tokens[1],
            nums[0],
            nums[1],
            nums[2],
            nums[3],
            nums[4],
        )
        if err is not None:
            return ["ERR " + err]
        return ["OK"]

    def cmd_fill(self, tokens):
        if not require_arity(tokens, 6):
            return ["ERR ARGS"]
        nums = []
        for index in range(1, 6):
            ok, value = parse_int(tokens[index])
            if not ok:
                return ["ERR ARGS"]
            nums.append(value)
        err = fill_rect(
            self.canvas,
            self.history,
            nums[0],
            nums[1],
            nums[2],
            nums[3],
            nums[4],
        )
        if err is not None:
            return ["ERR " + err]
        return ["OK"]

    def cmd_undo(self, tokens):
        if not require_arity(tokens, 2):
            return ["ERR ARGS"]
        ok, steps = parse_int(tokens[1])
        if not ok:
            return ["ERR ARGS"]
        err = self.history.undo(self.canvas, steps)
        if err is not None:
            return ["ERR " + err]
        return ["OK"]

    def cmd_pix(self, tokens):
        if not require_arity(tokens, 3):
            return ["ERR ARGS"]
        ok_x, x = parse_int(tokens[1])
        ok_y, y = parse_int(tokens[2])
        if not ok_x or not ok_y:
            return ["ERR ARGS"]
        if self.canvas is None:
            return ["ERR NOINIT"]
        found, value = pixel_value(self.canvas, x, y)
        if not found:
            return ["ERR BOUNDS"]
        return [str(value)]

    def cmd_stats(self, tokens):
        if len(tokens) != 1:
            return ["ERR ARGS"]
        return stats_lines(self.canvas)

    def dispatch(self, tokens):
        name = tokens[0]
        if name == "INIT":
            return self.cmd_init(tokens)
        if name == "DEF":
            return self.cmd_def(tokens)
        if name == "APPLY":
            return self.cmd_apply(tokens)
        if name == "FILL":
            return self.cmd_fill(tokens)
        if name == "UNDO":
            return self.cmd_undo(tokens)
        if name == "PIX":
            return self.cmd_pix(tokens)
        if name == "STATS":
            return self.cmd_stats(tokens)
        return ["ERR CMD"]


def run(source):
    engine = Engine()
    out = []
    for raw in source.splitlines():
        tokens = raw.split()
        if not tokens:
            continue
        if tokens[0] == "QUIT" or tokens[0] == "EOF":
            break
        out.extend(engine.dispatch(tokens))
    return out


def main():
    lines = run(sys.stdin.read())
    for line in lines:
        print(line)
    return 0


if __name__ == "__main__":
    sys.exit(main())
