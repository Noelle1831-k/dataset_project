"""Stateful domain operations, booking policy and command orchestration."""
from dataclasses import replace

import domain
import lexer
import metrics
import search


class OperationEngine:
    """Parses arguments, applies policy rules and journals every mutation."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def _entity_args(self, args, required, optional=()):
        """Decode a leading entity id plus its key=value payload."""
        if not args:
            return None, None, "ERR ARG"
        eid, err = lexer.decode_id(args[0])
        if err is not None:
            return None, None, err
        values, err = lexer.parse_key_values(args[1:])
        if err is not None:
            return None, None, err
        err = lexer.check_keys(values, required, optional)
        if err is not None:
            return None, None, err
        return eid, values, None

    def register(self, args):
        """REGISTER: validate invariants, store the event and journal it."""
        eid, values, err = self._entity_args(
            args, ("TYPE", "GUESTS", "BUDGET", "DATE", "VENUE"), ("PREFS",))
        if err is not None:
            return [], err
        event, err = domain.build_event(values, lexer)
        if err is not None:
            return [], err
        event = replace(event, eid=eid)
        if self.registry.get_event(eid) is not None:
            return [], "ERR DUP"
        self.journal.record(self.registry.snapshot())
        err = self.registry.add_event(event)
        if err is not None:
            return [], err
        return ["OK REGISTER " + eid], None

    def vendor(self, args):
        """VENDOR: validate the offer, store it and journal it."""
        vid, values, err = self._entity_args(args, ("CAT", "FEE", "CAP", "RATING"))
        if err is not None:
            return [], err
        vendor, err = domain.build_vendor(values, lexer)
        if err is not None:
            return [], err
        vendor = replace(vendor, vid=vid)
        if self.registry.get_vendor(vid) is not None:
            return [], "ERR DUP"
        self.journal.record(self.registry.snapshot())
        err = self.registry.add_vendor(vendor)
        if err is not None:
            return [], err
        return ["OK VENDOR " + vid], None

    def recommend(self, args):
        """RECOMMEND: rank one best vendor per considered category."""
        eid, values, err = self._entity_args(args, (), ("CAT",))
        if err is not None:
            return [], err
        event = self.registry.get_event(eid)
        if event is None:
            return [], "ERR NOTFOUND"
        if "CAT" in values:
            category, err = lexer.decode_enum(values["CAT"], domain.CATEGORIES)
            if err is not None:
                return [], err
            categories = (category,)
        elif event.prefs:
            categories = event.prefs
        else:
            categories = domain.CATEGORIES
        lines = []
        matched = 0
        for category in categories:
            best = search.pick_best(self.registry, event, category)
            if best is None:
                lines.append(metrics.render_rec(category, None, 0, 0))
            else:
                matched += 1
                score = domain.score_vendor(event, best)
                lines.append(metrics.render_rec(category, best.vid, score, best.fee))
        lines.append("OK RECOMMEND %d %d" % (matched, len(categories)))
        return lines, None

    def book(self, args):
        """BOOK: enforce capacity/budget/one-per-category policy, then commit."""
        eid, values, err = self._entity_args(args, ("VENDOR",))
        if err is not None:
            return [], err
        event = self.registry.get_event(eid)
        if event is None:
            return [], "ERR NOTFOUND"
        vendor = self.registry.get_vendor(values["VENDOR"])
        if vendor is None:
            return [], "ERR NOTFOUND"
        bookings = self.registry.bookings_for(eid)
        if any(b.vid == vendor.vid for b in bookings):
            return [], "ERR DUP"
        if any(b.category == vendor.category for b in bookings):
            return [], "ERR DUP"
        if vendor.capacity < event.guests:
            return [], "ERR CAPACITY"
        spent = sum(b.fee for b in bookings)
        if spent + vendor.fee > event.budget:
            return [], "ERR BUDGET"
        self.journal.record(self.registry.snapshot())
        self.registry.add_booking(domain.Booking(eid, vendor.vid, vendor.category, vendor.fee))
        remain = event.budget - spent - vendor.fee
        return ["OK BOOK %s %s remain=%d" % (eid, vendor.vid, remain)], None

    def filter(self, args):
        """FILTER: inclusive predicate scan over vendors with a sort mode."""
        values, err = lexer.parse_key_values(args)
        if err is not None:
            return [], err
        err = lexer.check_keys(values, ("CAT",),
                               ("MAXFEE", "MINRATING", "MINCAP", "SORT"))
        if err is not None:
            return [], err
        category, err = lexer.decode_enum(values["CAT"], domain.CATEGORIES)
        if err is not None:
            return [], err
        maxfee = None
        if "MAXFEE" in values:
            maxfee, err = lexer.decode_int(values["MAXFEE"], 0, 100000000)
            if err is not None:
                return [], err
        minrating = None
        if "MINRATING" in values:
            minrating, err = lexer.decode_int(values["MINRATING"], 0, 100)
            if err is not None:
                return [], err
        mincap = None
        if "MINCAP" in values:
            mincap, err = lexer.decode_int(values["MINCAP"], 0, 10000)
            if err is not None:
                return [], err
        mode, err = lexer.decode_enum(values.get("SORT", "fee"), domain.SORT_MODES)
        if err is not None:
            return [], err
        rows = search.filter_vendors(
            self.registry, category, maxfee, minrating, mincap, mode)
        lines = [metrics.render_vendor(vendor) for vendor in rows]
        lines.append("OK FILTER %d" % len(rows))
        return lines, None

    def report(self, args):
        """REPORT: budget utilisation plus mean/median/p90 booked fees."""
        if len(args) != 1:
            return [], "ERR ARG"
        eid, err = lexer.decode_id(args[0])
        if err is not None:
            return [], err
        event = self.registry.get_event(eid)
        if event is None:
            return [], "ERR NOTFOUND"
        return metrics.report_lines(self.registry, event), None

    def rollback(self, args):
        """ROLLBACK: restore the last n journal snapshots."""
        if len(args) != 1:
            return [], "ERR ARG"
        count, err = lexer.decode_int(args[0], 1, 1000000)
        if err is not None:
            return [], err
        err = self.journal.rollback(count, self.registry)
        if err is not None:
            return [], err
        return ["OK ROLLBACK %d depth=%d" % (count, self.journal.depth())], None
