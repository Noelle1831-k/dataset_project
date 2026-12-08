"""Stateful layout operations, policy checks and reply construction."""
from dataclasses import replace

import metrics
import search
from domain import (DomainError, KINDS, MAX_INK, MAX_SCALE, MAX_SIDE,
                    MAX_SLOTS, MIN_INK, MIN_SCALE, MIN_SIDE, Motif, Placement,
                    effective, fits)
from lexer import (TokenError, decode_command, decode_int_in, decode_word,
                   expect_arity, tokenize)


class OperationEngine:
    """Parses protocol lines and applies them to the shared registry."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal
        self.handlers = {
            "DEFINE": self.do_define,
            "FRAME": self.do_frame,
            "APPLY": self.do_apply,
            "CUSTOMIZE": self.do_customize,
            "ROLLBACK": self.do_rollback,
            "FILTER": self.do_filter,
            "REPORT": self.do_report,
        }

    def run(self, line):
        """Return (status, lines); never raises for malformed input."""
        try:
            tokens = tokenize(line)
            if not tokens:
                return ("OK", [])
            handler = self.handlers.get(decode_command(tokens[0]))
            if handler is None:
                return ("UNKNOWN_CMD", [])
            return handler(tokens[1:])
        except TokenError as err:
            return (err.code, [])
        except DomainError as err:
            return (err.code, [])

    def do_define(self, args):
        expect_arity(args, 5)
        ident = decode_word(args[0])
        kind = decode_word(args[1], 8).upper()
        if kind not in KINDS:
            raise DomainError("BAD_ARG")
        width = decode_int_in(args[2], MIN_SIDE, MAX_SIDE)
        height = decode_int_in(args[3], MIN_SIDE, MAX_SIDE)
        ink = decode_int_in(args[4], MIN_INK, MAX_INK)
        motif = self.registry.add_motif(Motif(ident, kind, width, height, ink))
        return ("OK", [f"OK DEFINE id={ident} kind={kind} w={width} h={height} "
                       f"ink={ink} area={motif.area()}"])

    def do_frame(self, args):
        expect_arity(args, 3)
        name = decode_word(args[0])
        width = decode_int_in(args[1], MIN_SIDE, MAX_SIDE)
        height = decode_int_in(args[2], MIN_SIDE, MAX_SIDE)
        panel = self.registry.add_panel(name, width, height)
        return ("OK", [f"OK FRAME panel={name} w={width} h={height} "
                       f"area={panel.area()}"])

    def do_apply(self, args):
        expect_arity(args, 5)
        panel = self.registry.panel(decode_word(args[0]))
        motif = self.registry.motif(decode_word(args[1]))
        x = decode_int_in(args[2], 0, MAX_SIDE)
        y = decode_int_in(args[3], 0, MAX_SIDE)
        scale = decode_int_in(args[4], MIN_SCALE, MAX_SCALE)
        eff_w = effective(motif.width, scale)
        eff_h = effective(motif.height, scale)
        if not fits(panel.width, panel.height, x, y, eff_w, eff_h):
            raise DomainError("BAD_ARG")
        if len(panel.placements) >= MAX_SLOTS:
            raise DomainError("LIMIT")
        self.journal.record(panel)
        placement = Placement(panel.next_slot, motif.ident, x, y, scale,
                             motif.ink, motif.width, motif.height)
        panel.placements.append(placement)
        panel.next_slot += 1
        self.registry.bump("applies")
        cov = placement.area_bps() // panel.area()
        return ("OK", [f"OK APPLY panel={panel.name} slot={placement.slot} "
                       f"motif={motif.ident} x={x} y={y} scale={scale} "
                       f"eff_w={eff_w} eff_h={eff_h} cov_bps={cov}"])

    def do_customize(self, args):
        expect_arity(args, 4)
        panel = self.registry.panel(decode_word(args[0]))
        slot = decode_int_in(args[1], 1, MAX_SIDE)
        field = decode_word(args[2], 8).lower()
        index = self.registry.slot_index(panel, slot)
        placement = panel.placements[index]
        if field == "remove":
            self.journal.record(panel)
            del panel.placements[index]
            self.registry.bump("removes")
            return ("OK", [f"OK CUSTOMIZE panel={panel.name} slot={slot} "
                           f"field=remove remaining={len(panel.placements)}"])
        if field not in ("ink", "scale", "x", "y"):
            raise DomainError("BAD_ARG")
        if field == "ink":
            value = decode_int_in(args[3], MIN_INK, MAX_INK)
        elif field == "scale":
            value = decode_int_in(args[3], MIN_SCALE, MAX_SCALE)
        else:
            value = decode_int_in(args[3], 0, MAX_SIDE)
        updated = replace(placement, **{field: value})
        if not fits(panel.width, panel.height, updated.x, updated.y,
                    updated.eff_width(), updated.eff_height()):
            raise DomainError("BAD_ARG")
        self.journal.record(panel)
        panel.placements[index] = updated
        self.registry.bump("customizes")
        return ("OK", [f"OK CUSTOMIZE panel={panel.name} slot={slot} "
                       f"field={field} value={value} eff_w={updated.eff_width()} "
                       f"eff_h={updated.eff_height()}"])

    def do_rollback(self, args):
        expect_arity(args, 2)
        panel = self.registry.panel(decode_word(args[0]))
        steps = decode_int_in(args[1], 1, MAX_SIDE)
        reverted = self.journal.rollback(panel, steps)
        self.registry.bump("rollbacks")
        return ("OK", [f"OK ROLLBACK panel={panel.name} reverted={reverted} "
                       f"depth={self.journal.levels(panel.name)} "
                       f"placements={len(panel.placements)}"])

    def do_filter(self, args):
        expect_arity(args, 1, 3)
        kind = decode_word(args[0], 8).upper()
        if kind != "ANY" and kind not in KINDS:
            raise DomainError("BAD_ARG")
        low = decode_int_in(args[1], MIN_INK, MAX_INK) if len(args) > 1 else MIN_INK
        high = decode_int_in(args[2], MIN_INK, MAX_INK) if len(args) > 2 else MAX_INK
        if low > high:
            raise DomainError("BAD_ARG")
        motifs = search.filter_motifs(self.registry.library(), kind, low, high)
        lines = [f"OK FILTER kind={kind} min_ink={low} max_ink={high} "
                 f"count={len(motifs)}"]
        lines.extend(metrics.render_motif(m) for m in motifs)
        return ("EMPTY" if not motifs else "OK", lines)

    def do_report(self, args):
        expect_arity(args, 1, 2)
        panel = self.registry.panel(decode_word(args[0]))
        top_k = 3
        if len(args) > 1:
            top_k = min(10, max(1, decode_int_in(args[1], -MAX_SIDE, MAX_SIDE)))
        lines = metrics.report_lines(panel, top_k)
        return ("EMPTY" if not panel.placements else "OK", lines)
