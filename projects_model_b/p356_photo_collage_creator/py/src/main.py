"""Collage command router and deterministic stdin-to-stdout CLI loop."""
import sys

from domain import MAX_BORDER, MAX_COLOR, MAX_SIDE, EngineError
from lexer import decode_command, decode_field, decode_id, decode_uint, require_arity, tokenize
from metrics import calculate, render_adjust, render_create, render_item, render_place, render_report
from ops import OperationEngine
from search import parse_filter, select_placements


def dispatch(tokens, engine):
    """Execute one tokenized command and return output lines."""
    command = decode_command(tokens[0])
    if command == "CREATE":
        require_arity(tokens, 5)
        canvas_id = decode_id(tokens[1])
        width = decode_uint(tokens[2], "width", MAX_SIDE)
        height = decode_uint(tokens[3], "height", MAX_SIDE)
        background = decode_uint(tokens[4], "bg", MAX_COLOR)
        canvas = engine.create(canvas_id, width, height, background)
        return [render_create(canvas)]
    if command == "PLACE":
        require_arity(tokens, 7)
        canvas_id, image_id = decode_id(tokens[1]), decode_id(tokens[2])
        x, y = decode_uint(tokens[3], "x", MAX_SIDE), decode_uint(tokens[4], "y", MAX_SIDE)
        w, h = decode_uint(tokens[5], "w", MAX_SIDE), decode_uint(tokens[6], "h", MAX_SIDE)
        placement = engine.place(canvas_id, image_id, x, y, w, h)
        return [render_place(canvas_id, placement)]
    if command == "ADJUST":
        require_arity(tokens, 5)
        canvas_id, image_id = decode_id(tokens[1]), decode_id(tokens[2])
        field = decode_field(tokens[3])
        maximum = 270 if field == "rotation" else MAX_BORDER if field == "border" else MAX_SIDE
        value = decode_uint(tokens[4], field, maximum)
        engine.adjust(canvas_id, image_id, field, value)
        return [render_adjust(canvas_id, image_id, field, value)]
    if command == "REMOVE":
        require_arity(tokens, 3)
        canvas_id, image_id = decode_id(tokens[1]), decode_id(tokens[2])
        engine.remove(canvas_id, image_id)
        return ["OK REMOVE " + canvas_id + " " + image_id]
    if command == "ROLLBACK":
        require_arity(tokens, 3)
        canvas_id = decode_id(tokens[1])
        steps = decode_uint(tokens[2], "steps", 1000000)
        count = engine.rollback(canvas_id, steps)
        return ["OK ROLLBACK " + canvas_id + " steps=" + str(steps) + " images=" + str(count)]
    if command == "FILTER":
        if len(tokens) < 2:
            raise EngineError("SYNTAX")
        canvas_id = decode_id(tokens[1])
        canvas = engine.repository.canvas(canvas_id)
        spec = parse_filter(tokens[2:])
        chosen = select_placements(canvas, spec)
        return ["COUNT " + str(len(chosen))] + [render_item(item) for item in chosen]
    if command == "REPORT":
        require_arity(tokens, 2)
        canvas_id = decode_id(tokens[1])
        canvas = engine.repository.canvas(canvas_id)
        values = calculate(canvas)
        return [render_report(canvas_id, values, canvas.background)]
    raise EngineError("SYNTAX")


def run_stream(text):
    """Process a complete stdin payload and return output lines plus stop flag."""
    engine = OperationEngine()
    output = []
    for raw in text.splitlines():
        tokens = tokenize(raw)
        if not tokens:
            continue
        if tokens[0] in ("EXIT", "QUIT"):
            if len(tokens) == 1:
                return output, True
            output.append("ERR SYNTAX")
            continue
        try:
            output.extend(dispatch(tokens, engine))
        except EngineError as fault:
            output.append("ERR " + fault.code)
    return output, False


def main():
    """Read all input, emit one line per result, and always exit zero."""
    text = sys.stdin.read()
    output, _ = run_stream(text)
    if output:
        sys.stdout.write("\n".join(output) + "\n")
    return 0


if __name__ == "__main__":
    sys.exit(main())
