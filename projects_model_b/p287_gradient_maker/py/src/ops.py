"""Stateful gradient operations, bounds policies and sampling math."""
import domain
import lexer
from domain import Gradient, Stop
from lexer import LexError

UPDATABLE = ("type", "angle", "opacity")


def blend(lo_value, hi_value, lo_pos, hi_pos, at):
    """Weighted integer blend; every numerator term stays non-negative."""
    return (lo_value * (hi_pos - at) + hi_value * (at - lo_pos)) // (hi_pos - lo_pos)


class Engine:
    """Applies mutating commands against a registry and its journal."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def define(self, fields):
        lexer.require(fields, ("id", "type", "angle"))
        gid = lexer.parse_id(fields)
        gtype = lexer.parse_type(fields)
        angle = lexer.parse_int(fields, "angle", 0, 359)
        if self.registry.get(gid) is not None:
            raise LexError("DUP_ID")
        self.journal.record()
        self.registry.add(Gradient(gid, gtype, angle))
        return "OK DEFINE id=%s type=%s angle=%d stops=0" % (gid, gtype, angle)

    def stop(self, fields):
        lexer.require(fields, ("id", "at", "color", "alpha"))
        gid = lexer.parse_id(fields)
        pos = lexer.parse_int(fields, "at", 0, 10000)
        rgb = lexer.parse_color(fields)
        alpha = lexer.parse_int(fields, "alpha", 0, 255)
        gradient = self.registry.get(gid)
        if gradient is None:
            raise LexError("NOT_FOUND")
        if gradient.find(pos) is None and len(gradient.stops) >= domain.MAX_STOPS:
            raise LexError("LIMIT")
        self.journal.record()
        gradient.put_stop(Stop(pos, rgb, alpha))
        return "OK STOP id=%s at=%d stops=%d" % (gid, pos, len(gradient.stops))

    def update(self, fields):
        lexer.require(fields, ("id",))
        gid = lexer.parse_id(fields)
        if not any(key in fields for key in UPDATABLE):
            raise LexError("BAD_ARG")
        gradient = self.registry.get(gid)
        if gradient is None:
            raise LexError("NOT_FOUND")
        gtype, angle, opacity = gradient.gtype, gradient.angle, gradient.opacity
        if "type" in fields:
            gtype = lexer.parse_type(fields)
        if "angle" in fields:
            angle = lexer.parse_int(fields, "angle", 0, 359)
        if "opacity" in fields:
            opacity = lexer.parse_int(fields, "opacity", 0, 100)
        self.journal.record()
        gradient.gtype, gradient.angle, gradient.opacity = gtype, angle, opacity
        return "OK UPDATE id=%s type=%s angle=%d opacity=%d" % (gid, gtype, angle, opacity)

    def remove(self, fields):
        lexer.require(fields, ("id",))
        gid = lexer.parse_id(fields)
        if self.registry.get(gid) is None:
            raise LexError("NOT_FOUND")
        self.journal.record()
        self.registry.remove(gid)
        return "OK REMOVE id=%s" % gid

    def sample(self, fields):
        lexer.require(fields, ("id", "at"))
        gid = lexer.parse_id(fields)
        at = lexer.parse_int(fields, "at", 0, 10000)
        gradient = self.registry.get(gid)
        if gradient is None:
            raise LexError("NOT_FOUND")
        stops = gradient.stops
        if not stops:
            raise LexError("EMPTY")
        exact = gradient.find(at)
        if exact is not None:
            rgb, alpha, mode = exact.rgb, exact.alpha, "exact"
        elif at < stops[0].pos:
            rgb, alpha, mode = stops[0].rgb, stops[0].alpha, "clamp_lo"
        elif at > stops[-1].pos:
            rgb, alpha, mode = stops[-1].rgb, stops[-1].alpha, "clamp_hi"
        else:
            index = 0
            while stops[index].pos <= at:
                index += 1
            low, high = stops[index - 1], stops[index]
            rgb = tuple(blend(low.rgb[c], high.rgb[c], low.pos, high.pos, at) for c in range(3))
            alpha = blend(low.alpha, high.alpha, low.pos, high.pos, at)
            mode = "between"
        color = domain.format_color(rgb)
        return "OK SAMPLE id=%s at=%d color=%s alpha=%d mode=%s" % (gid, at, color, alpha, mode)

    def rollback(self, fields):
        lexer.require(fields, ("n",))
        steps = lexer.parse_int(fields, "n", 1, 1000)
        applied = self.journal.rollback(steps)
        return "OK ROLLBACK applied=%d depth=%d" % (applied, self.journal.depth())
