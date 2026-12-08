"""Stateful SecureCam commands with validation and alert policy."""

from lexer import clean_id, clean_zone, parse_int, parse_pairs
from domain import (
    ALERT_LEVEL,
    KINDS,
    STATUSES,
    build_camera,
    event_delta,
    normalize_kind,
    normalize_status,
)
from journal import JournalLog
from metrics import build_report, render_camera
from registry import Registry
from search import select_cameras


def fail(code):
    """Build the single canonical error line."""
    return ["ERR " + code]


class OperationEngine:
    """Apply validated commands to one registry and its journal."""

    def __init__(self):
        self.registry = Registry()
        self.journal = JournalLog()

    def _take_snapshot(self):
        return self.registry.snapshot()

    def register(self, args):
        if len(args) != 3:
            return fail("ARG_COUNT")
        cid = clean_id(args[0])
        if cid is None:
            return fail("BAD_ID")
        zone = clean_zone(args[1])
        if zone is None:
            return fail("BAD_ZONE")
        priority = parse_int(args[2])
        if priority is None:
            return fail("BAD_NUMBER")
        if not 1 <= priority <= 5:
            return fail("BAD_PRIORITY")
        if self.registry.get(cid) is not None:
            return fail("DUPLICATE")
        camera = build_camera(cid, zone, priority)
        self.journal.record("REGISTER", self._take_snapshot())
        self.registry.add(camera)
        return [f"OK REGISTER id={cid} zone={zone} priority={priority}"]

    def update(self, args):
        if len(args) != 3:
            return fail("ARG_COUNT")
        cid = clean_id(args[0])
        if cid is None:
            return fail("BAD_ID")
        status = normalize_status(args[1])
        if status is None:
            return fail("BAD_STATUS")
        priority = parse_int(args[2])
        if priority is None:
            return fail("BAD_NUMBER")
        if not 1 <= priority <= 5:
            return fail("BAD_PRIORITY")
        camera = self.registry.get(cid)
        if camera is None:
            return fail("NOT_FOUND")
        self.journal.record("UPDATE", self._take_snapshot())
        camera.status = status
        camera.priority = priority
        return [f"OK UPDATE id={cid} status={status} priority={priority} risk={camera.risk()}"]

    def event(self, args):
        if len(args) != 3:
            return fail("ARG_COUNT")
        cid = clean_id(args[0])
        if cid is None:
            return fail("BAD_ID")
        severity = parse_int(args[1])
        if severity is None:
            return fail("BAD_NUMBER")
        if not 1 <= severity <= 5:
            return fail("BAD_RANGE")
        kind = normalize_kind(args[2])
        if kind is None:
            return fail("BAD_KIND")
        camera = self.registry.get(cid)
        if camera is None:
            return fail("NOT_FOUND")
        before = camera.risk()
        self.journal.record("EVENT", self._take_snapshot())
        camera.load += event_delta(severity, kind)
        camera.events += 1
        self.registry.total_events += 1
        after = camera.risk()
        if before < ALERT_LEVEL <= after:
            camera.alerts += 1
            self.registry.total_alerts += 1
        return [
            f"OK EVENT id={cid} severity={severity} kind={kind} risk={after} alerts={camera.alerts}"
        ]

    def remove(self, args):
        if len(args) != 1:
            return fail("ARG_COUNT")
        cid = clean_id(args[0])
        if cid is None:
            return fail("BAD_ID")
        if self.registry.get(cid) is None:
            return fail("NOT_FOUND")
        self.journal.record("REMOVE", self._take_snapshot())
        self.registry.remove(cid)
        return [f"OK REMOVE id={cid}"]

    def rollback(self, args):
        if len(args) != 1:
            return fail("ARG_COUNT")
        steps = parse_int(args[0])
        if steps is None:
            return fail("BAD_NUMBER")
        if not 1 <= steps <= 100:
            return fail("BAD_RANGE")
        if self.journal.depth() == 0:
            return fail("EMPTY")
        if not self.journal.can_rollback(steps):
            return fail("RANGE")
        applied = self.journal.rollback(self.registry, steps)
        return [f"OK ROLLBACK steps={applied} remaining={self.journal.depth()}"]

    def filter_cameras(self, args):
        pairs, error = parse_pairs(args, {"zone", "status", "minrisk", "sort", "top"})
        if error is not None:
            return fail(error.split()[1])
        zone = None
        if "zone" in pairs and pairs["zone"] != "*":
            zone = clean_zone(pairs["zone"])
            if zone is None:
                return fail("BAD_ZONE")
        status = None
        if "status" in pairs and pairs["status"] != "*":
            status = normalize_status(pairs["status"])
            if status is None:
                return fail("BAD_STATUS")
        minrisk = 0
        if "minrisk" in pairs:
            minrisk = parse_int(pairs["minrisk"])
            if minrisk is None:
                return fail("BAD_NUMBER")
            if not 0 <= minrisk <= 1000:
                return fail("BAD_RANGE")
        sort_mode = pairs.get("sort", "risk").lower()
        if sort_mode not in ("risk", "id", "events"):
            return fail("BAD_SORT")
        top = 10
        if "top" in pairs:
            top = parse_int(pairs["top"])
            if top is None:
                return fail("BAD_NUMBER")
            if not 1 <= top <= 50:
                return fail("BAD_RANGE")
        chosen = select_cameras(self.registry.values(), zone, status, minrisk, sort_mode, top)
        lines = [f"MATCH count={len(chosen)}"]
        for camera in chosen:
            lines.append(render_camera(camera))
        return lines

    def report(self, args):
        if args:
            return fail("ARG_COUNT")
        return [build_report(self.registry)]

    def dispatch(self, command, args):
        """Route one normalized command to its operation."""
        table = {
            "REGISTER": self.register,
            "UPDATE": self.update,
            "EVENT": self.event,
            "REMOVE": self.remove,
            "ROLLBACK": self.rollback,
            "FILTER": self.filter_cameras,
            "REPORT": self.report,
        }
        handler = table.get(command)
        if handler is None:
            return fail("UNKNOWN_COMMAND"), False
        return handler(args), False
