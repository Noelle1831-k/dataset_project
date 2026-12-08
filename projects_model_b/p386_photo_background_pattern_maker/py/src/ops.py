"""Stateful command policy and mutation orchestration."""
from domain import Canvas, Pattern, Shape, build_canvas
from journal import JournalLog
from lexer import decode_color, decode_id, decode_shape, decode_style
from metrics import format_filter, format_report
from registry import Registry
from search import filter_by_tone


def parse_number(token, low, high):
    """Decode a bounded integer, distinguishing type and range faults."""
    if token is None or not token.isdigit():
        return None, "BAD_INT"
    value = int(token)
    if value < low or value > high:
        return None, "RANGE"
    return value, None


def error(code):
    """Create a single error response."""
    return ["ERR " + code], False


class OperationEngine:
    """Validates commands, applies changes and records history."""

    def __init__(self):
        self.registry = Registry()
        self.journal = JournalLog()

    def handle(self, parts):
        """Route one tokenized command."""
        name = parts[0]
        if name == "CREATE":
            return self.create(parts)
        if name == "PATTERN":
            return self.pattern(parts)
        if name == "SHAPE":
            return self.shape(parts)
        if name == "FILTER":
            return self.filter(parts)
        if name == "INSPECT":
            return self.inspect(parts)
        if name == "ROLLBACK":
            return self.rollback(parts)
        if name == "REPORT":
            return self.report(parts)
        if name == "EXIT" or name == "QUIT":
            if len(parts) != 1:
                return error("SYNTAX")
            return [], True
        return error("SYNTAX")

    def create(self, parts):
        """Create a base canvas with bounded dimensions and tone."""
        if len(parts) != 5:
            return error("SYNTAX")
        ident = decode_id(parts[1])
        if ident is None:
            return error("BAD_ID")
        width, code = parse_number(parts[2], 1, 4096)
        if code is not None:
            return error(code)
        height, code = parse_number(parts[3], 1, 4096)
        if code is not None:
            return error(code)
        tone, code = parse_number(parts[4], 0, 255)
        if code is not None:
            return error(code)
        if self.registry.get(ident) is not None:
            return error("DUP_ID")
        self.journal.record(self.registry)
        self.registry.add(build_canvas(ident, width, height, tone))
        return ["OK CREATED " + ident], False

    def pattern(self, parts):
        """Attach or replace the single pattern layer."""
        if len(parts) != 6:
            return error("SYNTAX")
        ident = decode_id(parts[1])
        if ident is None:
            return error("BAD_ID")
        canvas = self.registry.get(ident)
        if canvas is None:
            return error("NOT_FOUND")
        style = decode_style(parts[2])
        if style is None:
            return error("BAD_STYLE")
        scale, code = parse_number(parts[3], 1, 16)
        if code is not None:
            return error(code)
        opacity, code = parse_number(parts[4], 0, 100)
        if code is not None:
            return error(code)
        color = decode_color(parts[5])
        if color is None:
            return error("BAD_COLOR")
        self.journal.record(self.registry)
        canvas.pattern = Pattern(style, scale, opacity, color)
        return ["OK PATTERN " + ident], False

    def shape(self, parts):
        """Append a bounded decorative shape inside canvas coordinates."""
        if len(parts) != 6:
            return error("SYNTAX")
        ident = decode_id(parts[1])
        if ident is None:
            return error("BAD_ID")
        canvas = self.registry.get(ident)
        if canvas is None:
            return error("NOT_FOUND")
        kind = decode_shape(parts[2])
        if kind is None:
            return error("BAD_SHAPE")
        x, code = parse_number(parts[3], 0, canvas.width - 1)
        if code is not None:
            return error(code)
        y, code = parse_number(parts[4], 0, canvas.height - 1)
        if code is not None:
            return error(code)
        size, code = parse_number(parts[5], 1, 64)
        if code is not None:
            return error(code)
        if canvas.shape_count() >= 50:
            return error("LIMIT")
        self.journal.record(self.registry)
        canvas.shapes.append(Shape(kind, x, y, size))
        return ["OK SHAPE " + ident + " " + str(canvas.shape_count())], False

    def filter(self, parts):
        """Scan base tones and return a sorted match block."""
        if len(parts) != 3:
            return error("SYNTAX")
        low, code = parse_number(parts[1], 0, 255)
        if code is not None:
            return error(code)
        high, code = parse_number(parts[2], 0, 255)
        if code is not None:
            return error(code)
        if low > high:
            return error("RANGE")
        matches = filter_by_tone(self.registry.canvases(), low, high)
        return format_filter(matches), False

    def inspect(self, parts):
        """Render a complete entity view."""
        if len(parts) != 2:
            return error("SYNTAX")
        ident = decode_id(parts[1])
        if ident is None:
            return error("BAD_ID")
        canvas = self.registry.get(ident)
        if canvas is None:
            return error("NOT_FOUND")
        lines = ["CANVAS " + ident + " " + str(canvas.width) + " " + str(canvas.height) + " " + str(canvas.tone)]
        if canvas.has_pattern():
            p = canvas.pattern
            lines.append("PATTERN " + p.style + " " + str(p.scale) + " " + str(p.opacity) + " " + p.color)
        else:
            lines.append("PATTERN none")
        lines.append("SHAPES " + str(canvas.shape_count()))
        lines.append("SCORE " + str(canvas.score()))
        return lines, False

    def rollback(self, parts):
        """Replay stored snapshots backwards."""
        if len(parts) != 2:
            return error("SYNTAX")
        steps, code = parse_number(parts[1], 1, 100000)
        if code is not None:
            return error(code)
        if self.journal.depth() == 0:
            return error("NO_HISTORY")
        applied = self.journal.rollback(self.registry, steps)
        return ["OK ROLLBACK " + str(applied)], False

    def report(self, parts):
        """Emit aggregate counters and a three-place leaderboard."""
        if len(parts) != 1:
            return error("SYNTAX")
        return format_report(self.registry), False
