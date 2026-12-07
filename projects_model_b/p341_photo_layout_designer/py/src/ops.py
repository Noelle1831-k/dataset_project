"""Stateful layout operations, policy rules and mutation wiring."""

import domain
import metrics
import search
from journal import JournalLog
from lexer import LexError, decode_id, decode_uint
from registry import LayoutRegistry


class Outcome:
    """Result envelope carrying a success flag, output lines and a stop flag."""

    def __init__(self, ok, lines, stop=False):
        self.ok = ok
        self.lines = lines
        self.stop = stop


def _ok(lines):
    return Outcome(True, lines)


def _err(code):
    return Outcome(False, ["ERR " + code])


def _arity(args, expected):
    if len(args) != expected:
        raise LexError("ARGS")


class OperationEngine:
    """Dispatch table plus the mutation policy for every domain verb."""

    def __init__(self, registry=None, journal=None):
        self.reg = registry if registry is not None else LayoutRegistry()
        self.log = journal if journal is not None else JournalLog()
        self.handlers = {
            "LAYOUT": self.cmd_layout,
            "PLACE": self.cmd_place,
            "MOVE": self.cmd_move,
            "STYLE": self.cmd_style,
            "REMOVE": self.cmd_remove,
            "ROLLBACK": self.cmd_rollback,
            "INSPECT": self.cmd_inspect,
            "FIT": self.cmd_fit,
            "REPORT": self.cmd_report,
        }

    def handle(self, verb, args):
        """Route one tokenised line, converting LexError into an ERR line."""
        if verb in ("EXIT", "QUIT"):
            return Outcome(True, [], True)
        handler = self.handlers.get(verb)
        if handler is None:
            return _err("SYNTAX")
        try:
            return handler(args)
        except LexError as exc:
            return _err(exc.code)

    def _layout(self, ident):
        layout = self.reg.get(ident)
        if layout is None:
            raise LexError("LAYOUT_NOT_FOUND")
        return layout

    def _frame(self, layout, photo):
        frame = self.reg.frame(layout, photo)
        if frame is None:
            raise LexError("FRAME_NOT_FOUND")
        return frame

    def _snapshot(self, layout, kind):
        self.log.record(layout.ident, kind, layout.snapshot())

    def cmd_layout(self, args):
        """Define a fresh canvas, refusing identifiers that are already live."""
        _arity(args, 3)
        ident = decode_id(args[0])
        width = decode_uint(args[1], domain.CANVAS_MIN, domain.CANVAS_MAX)
        height = decode_uint(args[2], domain.CANVAS_MIN, domain.CANVAS_MAX)
        if self.reg.create(ident, width, height) is None:
            return _err("LAYOUT_EXISTS")
        self.log.forget(ident)
        return _ok([f"OK LAYOUT {ident} canvas={width}x{height}"])

    def cmd_place(self, args):
        """Place a new frame, deriving the smallest free depth slot."""
        _arity(args, 6)
        layout_id = decode_id(args[0])
        photo = decode_id(args[1])
        x = decode_uint(args[2], domain.COORD_MIN, domain.COORD_MAX)
        y = decode_uint(args[3], domain.COORD_MIN, domain.COORD_MAX)
        w = decode_uint(args[4], domain.FRAME_MIN, domain.FRAME_MAX)
        h = decode_uint(args[5], domain.FRAME_MIN, domain.FRAME_MAX)
        layout = self._layout(layout_id)
        if self.reg.has_frame(layout, photo):
            return _err("DUPLICATE")
        if not domain.frame_fits(layout, x, y, w, h):
            return _err("BOUNDS")
        slot = domain.first_free_zorder(layout)
        if slot is None:
            return _err("ZORDER")
        frame = domain.build_frame(photo, x, y, w, h, 0, slot)
        self._snapshot(layout, "PLACE")
        self.reg.put(layout, frame)
        self.reg.touch()
        return _ok([f"OK PLACE {layout_id} {photo} x={x} y={y} w={w} h={h} "
                    f"border=0 z={slot} area={frame.area()}"])

    def cmd_move(self, args):
        """Reposition a frame while preserving its size, border and depth."""
        _arity(args, 4)
        layout_id = decode_id(args[0])
        photo = decode_id(args[1])
        x = decode_uint(args[2], domain.COORD_MIN, domain.COORD_MAX)
        y = decode_uint(args[3], domain.COORD_MIN, domain.COORD_MAX)
        layout = self._layout(layout_id)
        frame = self._frame(layout, photo)
        if not domain.frame_fits(layout, x, y, frame.w, frame.h):
            return _err("BOUNDS")
        moved = domain.build_frame(photo, x, y, frame.w, frame.h, frame.border, frame.zorder)
        self._snapshot(layout, "MOVE")
        self.reg.put(layout, moved)
        self.reg.touch()
        return _ok([f"OK MOVE {layout_id} {photo} x={x} y={y}"])

    def cmd_style(self, args):
        """Restyle border width and depth slot without touching geometry."""
        _arity(args, 4)
        layout_id = decode_id(args[0])
        photo = decode_id(args[1])
        border = decode_uint(args[2], domain.BORDER_MIN, domain.BORDER_MAX)
        zorder = decode_uint(args[3], domain.ZORDER_MIN, domain.ZORDER_MAX)
        layout = self._layout(layout_id)
        frame = self._frame(layout, photo)
        if domain.zorder_conflict(layout, zorder, skip=photo) is not None:
            return _err("ZORDER")
        styled = domain.build_frame(photo, frame.x, frame.y, frame.w, frame.h, border, zorder)
        self._snapshot(layout, "STYLE")
        self.reg.put(layout, styled)
        self.reg.touch()
        return _ok([f"OK STYLE {layout_id} {photo} border={border} z={zorder}"])

    def cmd_remove(self, args):
        """Delete a frame and report the remaining frame count."""
        _arity(args, 2)
        layout_id = decode_id(args[0])
        photo = decode_id(args[1])
        layout = self._layout(layout_id)
        self._frame(layout, photo)
        self._snapshot(layout, "REMOVE")
        self.reg.drop(layout, photo)
        self.reg.touch()
        return _ok([f"OK REMOVE {layout_id} {photo} frames={self.reg.frame_count(layout)}"])

    def cmd_rollback(self, args):
        """Restore the newest snapshot for a layout."""
        _arity(args, 1)
        layout_id = decode_id(args[0])
        layout = self._layout(layout_id)
        restored = self.log.undo(layout_id)
        if restored is None:
            return _err("ROLLBACK_EMPTY")
        kind, frames = restored
        layout.frames = frames
        self.reg.touch()
        return _ok([f"OK ROLLBACK {layout_id} frames={self.reg.frame_count(layout)} action={kind}"])

    def cmd_inspect(self, args):
        """Emit the canonical record for one frame."""
        _arity(args, 2)
        layout_id = decode_id(args[0])
        photo = decode_id(args[1])
        layout = self._layout(layout_id)
        frame = self._frame(layout, photo)
        return _ok([metrics.format_frame(layout_id, frame)])

    def cmd_fit(self, args):
        """Report coverage plus a top-K leaderboard ordered by the ranking key."""
        _arity(args, 2)
        layout_id = decode_id(args[0])
        limit = decode_uint(args[1], 0, 50)
        layout = self._layout(layout_id)
        lines = [metrics.format_fit(layout)]
        ranked = search.rank_frames(list(layout.frames.values()), limit)
        for index, frame in enumerate(ranked, 1):
            lines.append(metrics.format_rank(index, frame))
        return _ok(lines)

    def cmd_report(self, args):
        """Emit the single-line aggregate report for a layout."""
        _arity(args, 1)
        layout_id = decode_id(args[0])
        layout = self._layout(layout_id)
        frames = list(layout.frames.values())
        bordered = len(search.filter_frames(frames, lambda f: f.border >= 1))
        hero = search.largest_frame(frames)
        return _ok([metrics.format_report(layout, bordered, hero)])
