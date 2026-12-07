"""Stateful command policies for projects, swatches, and rollback."""

from lexer import decode_bucket, decode_hex, decode_project, decode_uint
from registry import Registry
from journal import JournalLog
from domain import MAX_COLORS, MAX_PALETTE, MAX_WEIGHT, build_color
from search import filter_colors, top_palette
from metrics import rollup, render_palette, render_metrics


def error(code):
    """Render the canonical recoverable error line."""
    return ["ERR " + code]


class OperationEngine:
    """Applies one parsed command to registry, journal, and formatters."""

    def __init__(self):
        self.registry = Registry()
        self.journal = JournalLog()

    def execute(self, command, args):
        """Dispatch a parsed command and always return output lines."""
        if command == "CREATE":
            return self._create(args)
        if command == "ADD":
            return self._add(args)
        if command == "UPDATE":
            return self._update(args)
        if command == "REMOVE":
            return self._remove(args)
        if command == "FILTER":
            return self._filter(args)
        if command == "PALETTE":
            return self._palette(args)
        if command == "ROLLBACK":
            return self._rollback(args)
        return error("UNKNOWN")

    def _create(self, args):
        project_id = decode_project(args[0])
        if project_id is None:
            return error("BAD_ID")
        if self.registry.has(project_id):
            return error("EXISTS")
        if self.registry.at_capacity():
            return error("CAPACITY")
        self.registry.create(project_id)
        self.journal.ensure(project_id)
        return ["OK CREATE " + project_id]

    def _add(self, args):
        project_id = decode_project(args[0])
        hex_value = decode_hex(args[1])
        weight = decode_uint(args[2], 1, MAX_WEIGHT)
        if project_id is None:
            return error("BAD_ID")
        if not self.registry.has(project_id):
            return error("NOT_FOUND")
        if hex_value is None:
            return error("BAD_HEX")
        if weight is None:
            return error("BAD_WEIGHT")
        if self.registry.find(project_id, hex_value) is not None:
            return error("EXISTS")
        if len(self.registry.colors(project_id)) >= MAX_COLORS:
            return error("CAPACITY")
        self.journal.push(project_id, self.registry.snapshot(project_id))
        if not self.registry.add(project_id, build_color(hex_value, weight)):
            return error("CAPACITY")
        return ["OK ADD %s %s %d" % (project_id, hex_value, weight)]

    def _update(self, args):
        project_id = decode_project(args[0])
        hex_value = decode_hex(args[1])
        weight = decode_uint(args[2], 1, MAX_WEIGHT)
        if project_id is None:
            return error("BAD_ID")
        if not self.registry.has(project_id):
            return error("NOT_FOUND")
        if hex_value is None:
            return error("BAD_HEX")
        if weight is None:
            return error("BAD_WEIGHT")
        if self.registry.find(project_id, hex_value) is None:
            return error("NOT_FOUND")
        self.journal.push(project_id, self.registry.snapshot(project_id))
        self.registry.update(project_id, hex_value, weight)
        return ["OK UPDATE %s %s %d" % (project_id, hex_value, weight)]

    def _remove(self, args):
        project_id = decode_project(args[0])
        hex_value = decode_hex(args[1])
        if project_id is None:
            return error("BAD_ID")
        if not self.registry.has(project_id):
            return error("NOT_FOUND")
        if hex_value is None:
            return error("BAD_HEX")
        if self.registry.find(project_id, hex_value) is None:
            return error("NOT_FOUND")
        self.journal.push(project_id, self.registry.snapshot(project_id))
        self.registry.remove(project_id, hex_value)
        return ["OK REMOVE %s %s" % (project_id, hex_value)]

    def _filter(self, args):
        project_id = decode_project(args[0])
        minimum = decode_uint(args[1], 0, MAX_WEIGHT)
        bucket = decode_bucket(args[2])
        if project_id is None:
            return error("BAD_ID")
        if not self.registry.has(project_id):
            return error("NOT_FOUND")
        if minimum is None:
            return error("BAD_ARG")
        if bucket is None:
            return error("BAD_BUCKET")
        items = filter_colors(self.registry.colors(project_id), minimum, bucket)
        bucket_text = "*" if bucket < 0 else str(bucket)
        body = ",".join(item.label() for item in items) if items else "-"
        return ["FILTER %s %d %s %s" % (project_id, len(items), bucket_text, body)]

    def _palette(self, args):
        project_id = decode_project(args[0])
        count = decode_uint(args[1], 1, MAX_PALETTE)
        if project_id is None:
            return error("BAD_ID")
        if not self.registry.has(project_id):
            return error("NOT_FOUND")
        if count is None:
            return error("BAD_ARG")
        colors = self.registry.colors(project_id)
        selected = top_palette(colors, count)
        summary = rollup(colors)
        return [render_palette(project_id, selected), render_metrics(summary)]

    def _rollback(self, args):
        project_id = decode_project(args[0])
        steps = decode_uint(args[1], 0, 1000)
        if project_id is None:
            return error("BAD_ID")
        if not self.registry.has(project_id):
            return error("NOT_FOUND")
        if steps is None:
            return error("BAD_ARG")
        if steps == 0:
            restored = self.registry.snapshot(project_id)
            depth = self.journal.depth(project_id)
        else:
            restored, depth = self.journal.rewind(project_id, steps)
            self.registry.restore(project_id, restored)
        return ["ROLLBACK %s %d %d" % (project_id, len(restored), depth)]
