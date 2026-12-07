"""Stateful trip operations, policy guards and command handlers."""
import domain
import lexer
import metrics
import search

REGISTER_KEYS = ("id", "mode", "distance_m", "base_min", "traffic_bps", "wait_min")
UPDATE_KEYS = ("id", "mode", "distance_m", "base_min", "traffic_bps", "wait_min")
FILTER_KEYS = ("mode", "status", "min_distance_m", "max_distance_m",
               "sort", "order", "limit")


class OperationEngine:
    """Coordinates registry mutations, journaling and query rendering."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def _trip(self, fields):
        tid, err = lexer.parse_id(fields["id"])
        if err:
            return None, err
        trip = self.registry.get(tid)
        if trip is None:
            return None, "ERR NOT_FOUND id=" + tid
        return trip, None

    def register(self, fields):
        """Validate and create one planned trip."""
        err = lexer.check_allowed(fields, REGISTER_KEYS)
        if err:
            return None, err
        err = lexer.require_fields(fields, REGISTER_KEYS)
        if err:
            return None, err
        tid, err = lexer.parse_id(fields["id"])
        if err:
            return None, err
        mode, err = lexer.parse_enum(fields["mode"], domain.MODE_NAMES, "mode")
        if err:
            return None, err
        distance, err = lexer.parse_int(fields["distance_m"], "distance_m", 0, 1000000)
        if err:
            return None, err
        base, err = lexer.parse_int(fields["base_min"], "base_min", 0, 1440)
        if err:
            return None, err
        traffic, err = lexer.parse_int(fields["traffic_bps"], "traffic_bps", 0, 10000)
        if err:
            return None, err
        wait, err = lexer.parse_int(fields["wait_min"], "wait_min", 0, 1440)
        if err:
            return None, err
        if self.registry.get(tid) is not None:
            return None, "ERR CONFLICT id=" + tid + " reason=exists"
        self.journal.record_absent(tid)
        trip = domain.new_trip(tid, mode, distance, base, traffic, wait)
        self.registry.put(trip)
        line = "OK REGISTER id={} status=planned estimate_min={}".format(
            tid, trip.estimate_min)
        return [line], None

    def update(self, fields):
        """Apply mutable fields and refresh the integer estimate."""
        err = lexer.check_allowed(fields, UPDATE_KEYS)
        if err:
            return None, err
        err = lexer.require_fields(fields, ("id",))
        if err:
            return None, err
        trip, err = self._trip(fields)
        if err:
            return None, err
        if trip.status == domain.STATUS_DONE:
            return None, "ERR CONFLICT id=" + trip.tid + " reason=completed"
        if len(fields) == 1:
            return None, "ERR ARG key=field"
        changed = {}
        if "mode" in fields:
            changed["mode"], err = lexer.parse_enum(
                fields["mode"], domain.MODE_NAMES, "mode")
            if err:
                return None, err
        for key, high in (("distance_m", 1000000), ("base_min", 1440),
                          ("traffic_bps", 10000), ("wait_min", 1440)):
            if key in fields:
                changed[key], err = lexer.parse_int(fields[key], key, 0, high)
                if err:
                    return None, err
        self.journal.record_before(trip)
        for key, value in changed.items():
            setattr(trip, key, value)
        domain.refresh_estimate(trip)
        return ["OK UPDATE id={} estimate_min={}".format(trip.tid, trip.estimate_min)], None

    def start(self, fields):
        """Move a planned trip into the active state."""
        err = lexer.check_allowed(fields, ("id",))
        if err:
            return None, err
        err = lexer.require_fields(fields, ("id",))
        if err:
            return None, err
        trip, err = self._trip(fields)
        if err:
            return None, err
        if trip.status != domain.STATUS_PLANNED:
            return None, "ERR CONFLICT id=" + trip.tid + " reason=state"
        self.journal.record_before(trip)
        trip.status = domain.STATUS_ACTIVE
        line = "OK START id={} status=active estimate_min={}".format(
            trip.tid, trip.estimate_min)
        return [line], None

    def complete(self, fields):
        """Record actual minutes for an active trip and raise late alerts."""
        err = lexer.check_allowed(fields, ("id", "actual_min"))
        if err:
            return None, err
        err = lexer.require_fields(fields, ("id", "actual_min"))
        if err:
            return None, err
        trip, err = self._trip(fields)
        if err:
            return None, err
        if trip.status != domain.STATUS_ACTIVE:
            return None, "ERR CONFLICT id=" + trip.tid + " reason=not_active"
        actual, err = lexer.parse_int(fields["actual_min"], "actual_min", 0, 10000)
        if err:
            return None, err
        self.journal.record_before(trip)
        trip.actual_min = actual
        trip.status = domain.STATUS_DONE
        delta = actual - trip.estimate_min
        lines = ["OK COMPLETE id={} status=done actual_min={} delta_min={}".format(
            trip.tid, actual, delta)]
        if domain.is_late(trip):
            lines.append("ALERT id={} late_min={}".format(
                trip.tid, domain.late_minutes(trip)))
        return lines, None

    def remove(self, fields):
        """Delete a trip while preserving a reversible snapshot."""
        err = lexer.check_allowed(fields, ("id",))
        if err:
            return None, err
        err = lexer.require_fields(fields, ("id",))
        if err:
            return None, err
        trip, err = self._trip(fields)
        if err:
            return None, err
        self.journal.record_before(trip)
        self.registry.remove(trip.tid)
        return ["OK REMOVE id=" + trip.tid], None

    def filter(self, fields):
        """Validate query parameters then delegate sorting to search."""
        err = lexer.check_allowed(fields, FILTER_KEYS)
        if err:
            return None, err
        mode = None
        status = None
        low, high = 0, 1000000
        sort_key, order, limit = "id", "asc", 0
        if "mode" in fields:
            mode, err = lexer.parse_enum(fields["mode"], domain.MODE_NAMES, "mode")
            if err:
                return None, err
        if "status" in fields:
            status, err = lexer.parse_enum(
                fields["status"], domain.STATUS_NAMES, "status")
            if err:
                return None, err
        if "min_distance_m" in fields:
            low, err = lexer.parse_int(fields["min_distance_m"], "min_distance_m",
                                       0, 1000000)
            if err:
                return None, err
        if "max_distance_m" in fields:
            high, err = lexer.parse_int(fields["max_distance_m"], "max_distance_m",
                                        0, 1000000)
            if err:
                return None, err
        if low > high:
            return None, "ERR RANGE key=distance_range"
        if "sort" in fields:
            sort_key, err = lexer.parse_enum(
                fields["sort"], ("id", "distance", "estimate", "actual"), "sort")
            if err:
                return None, err
        if "order" in fields:
            order, err = lexer.parse_enum(fields["order"], ("asc", "desc"), "order")
            if err:
                return None, err
        if "limit" in fields:
            limit, err = lexer.parse_int(fields["limit"], "limit", 1, 100)
            if err:
                return None, err
        rows = search.select_trips(self.registry.all_trips(), mode, status,
                                   low, high, sort_key, order, limit)
        lines = ["FILTER count=" + str(len(rows))]
        for trip in rows:
            lines.append(metrics.format_trip(trip))
        return lines, None

    def report(self, fields):
        """Emit aggregate metrics; REPORT accepts no fields."""
        if fields:
            first = next(iter(fields))
            return None, "ERR ARG key=" + first
        return [metrics.report_line(self.registry)], None

    def rollback(self, fields):
        """Undo the requested number of recent mutations."""
        err = lexer.check_allowed(fields, ("steps",))
        if err:
            return None, err
        err = lexer.require_fields(fields, ("steps",))
        if err:
            return None, err
        steps, err = lexer.parse_int(fields["steps"], "steps", 1, 1000)
        if err:
            return None, err
        if self.journal.depth() == 0:
            return None, "ERR EMPTY what=journal"
        restored = self.journal.rollback(self.registry, steps)
        line = "OK ROLLBACK steps={} restored={}".format(steps, restored)
        return [line], None
