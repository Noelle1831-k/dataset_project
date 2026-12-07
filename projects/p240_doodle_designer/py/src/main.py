"""Doodle Designer stdin/stdout command router."""

import os
import sys

BASE = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
if BASE not in sys.path:
    sys.path.insert(0, BASE)
if __package__ in (None, ""):
    __package__ = "src"

from . import analytics
from . import history
from . import mutations
from . import parser
from . import query
from . import ranking
from . import store


def number(token):
    value = parser.parse_int(token, -100000000, 100000000)
    if value is None:
        return None
    return value


def dispatch(doodle, parts):
    command = parts[0]
    args = parts[1:]
    if command == "SETUP":
        if len(args) != 2:
            return doodle, ["ERR ARGS"]
        width = number(args[0])
        height = number(args[1])
        if width is None or height is None:
            return doodle, ["ERR INT"]
        if width < 1 or width > 10000 or height < 1 or height > 10000:
            return doodle, ["ERR RANGE"]
        return store.Doodle(width, height), []
    if command == "LAYER":
        return layer_command(doodle, args)
    if command == "DRAW":
        return draw_command(doodle, args)
    if command == "ERASE":
        if len(args) != 1:
            return doodle, ["ERR ARGS"]
        stroke_id = number(args[0])
        if stroke_id is None:
            return doodle, ["ERR INT"]
        error = mutations.erase_stroke(doodle, stroke_id)
        return doodle, [] if error is None else [f"ERR {error}"]
    if command == "UNDO":
        if args:
            return doodle, ["ERR ARGS"]
        error = history.undo(doodle)
        return doodle, [] if error is None else [f"ERR {error}"]
    if command == "QUERY":
        return query_command(doodle, args)
    return doodle, ["ERR CMD"]


def layer_command(doodle, args):
    if len(args) < 2:
        return doodle, ["ERR ARGS"]
    action = args[0]
    if action == "ADD":
        if len(args) != 3:
            return doodle, ["ERR ARGS"]
        layer_id = number(args[1])
        if layer_id is None:
            return doodle, ["ERR INT"]
        if layer_id < 1 or layer_id > 1000000:
            return doodle, ["ERR RANGE"]
        error = mutations.add_layer(doodle, layer_id, args[2])
        return doodle, [] if error is None else [f"ERR {error}"]
    if action in ("MOVE", "DROP"):
        expected = 3 if action == "MOVE" else 2
        if len(args) != expected:
            return doodle, ["ERR ARGS"]
        layer_id = number(args[1])
        if layer_id is None:
            return doodle, ["ERR INT"]
        if action == "MOVE":
            position = number(args[2])
            if position is None:
                return doodle, ["ERR INT"]
            error = mutations.move_layer(doodle, layer_id, position)
        else:
            error = mutations.drop_layer(doodle, layer_id)
        return doodle, [] if error is None else [f"ERR {error}"]
    return doodle, ["ERR CMD"]


def draw_command(doodle, args):
    if len(args) != 9:
        return doodle, ["ERR ARGS"]
    values = [number(token) for token in args[:8]]
    if any(value is None for value in values):
        return doodle, ["ERR INT"]
    stroke_id, layer_id, x1, y1, x2, y2, width, opacity = values
    color = parser.parse_color(args[8])
    if color is None:
        return doodle, ["ERR COLOR"]
    if width < 1 or width > 64 or opacity < 0 or opacity > 10000:
        return doodle, ["ERR RANGE"]
    error = mutations.draw_stroke(doodle, stroke_id, layer_id, x1, y1, x2, y2,
                                  width, opacity, color)
    return doodle, [] if error is None else [f"ERR {error}"]


def query_command(doodle, args):
    if not args:
        return doodle, ["ERR ARGS"]
    kind = args[0]
    if kind == "LIST" and len(args) == 1:
        return doodle, query.list_view(doodle)
    if kind == "STATS" and len(args) == 1:
        return doodle, analytics.stats_view(doodle)
    if kind in ("GET", "LAYER", "TOP", "HIST"):
        if len(args) != 2:
            return doodle, ["ERR ARGS"]
        value = number(args[1])
        if value is None:
            return doodle, ["ERR INT"]
        if kind == "GET":
            return doodle, query.get_stroke(doodle, value)
        if kind == "LAYER":
            return doodle, query.layer_view(doodle, value)
        if kind == "TOP":
            if value < 1 or value > 1000:
                return doodle, ["ERR RANGE"]
            return doodle, ranking.rank_view(doodle, value)
        if value < 1 or value > 32:
            return doodle, ["ERR RANGE"]
        return doodle, analytics.histogram_view(doodle, value)
    return doodle, ["ERR CMD"]


def main():
    doodle = store.Doodle(0, 0)
    for raw in sys.stdin:
        line = raw.strip()
        if not line:
            continue
        parts = line.split()
        if parts[0] == "QUIT":
            break
        doodle, output = dispatch(doodle, parts)
        for text in output:
            print(text)


if __name__ == "__main__":
    main()
