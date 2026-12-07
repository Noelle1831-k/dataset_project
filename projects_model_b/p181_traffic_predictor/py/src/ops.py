"""Stateful traffic operations, validation policy, and alert accounting."""
from domain import make_segment, predict
from journal import JournalLog
from lexer import is_token, parse_bounded, parse_field, parse_status
from registry import Registry

LIMITS = {
    "length": (100, 100000),
    "freeflow": (5, 120),
    "capacity": (100, 10000),
    "volume": (0, 50000),
}
UPDATE_FIELDS = {"volume", "capacity", "freeflow", "status"}


def fail(code):
    return {"ok": False, "code": code}


class OperationEngine:
    def __init__(self):
        self.registry = Registry()
        self.journal = JournalLog()
        self.alerts = 0

    def _snapshot(self):
        return {"segments": self.registry.snapshot(), "alerts": self.alerts}

    def register(self, args):
        if len(args) != 6:
            return fail("BAD_ARITY")
        sid, corridor = args[0], args[1]
        if not is_token(sid) or not is_token(corridor):
            return fail("BAD_ID")
        nums = []
        for raw, key in zip(args[2:], ("length", "freeflow", "capacity", "volume")):
            value, err = parse_bounded(raw, *LIMITS[key])
            if err is not None:
                return fail(err)
            nums.append(value)
        if self.registry.lookup(sid) is not None:
            return fail("DUPLICATE_ID")
        segment = make_segment(sid, corridor, nums[0], nums[1], nums[2], nums[3])
        self.journal.record(self._snapshot())
        self.registry.add(segment)
        return {"ok": True, "kind": "register", "id": sid, "corridor": corridor}

    def update(self, args):
        if len(args) != 3:
            return fail("BAD_ARITY")
        sid, raw_field, raw_value = args
        segment = self.registry.lookup(sid)
        if segment is None:
            return fail("NOT_FOUND")
        field = parse_field(raw_field)
        if field not in UPDATE_FIELDS:
            return fail("BAD_FIELD")
        if field == "status":
            value = parse_status(raw_value)
            if value is None:
                return fail("BAD_STATUS")
        else:
            key = "length" if field == "length" else field
            value, err = parse_bounded(raw_value, *LIMITS[field])
            if err is not None:
                return fail(err)
        self.journal.record(self._snapshot())
        if field == "status":
            segment.status = value
        elif field == "volume":
            segment.volume_vph = value
        elif field == "capacity":
            segment.capacity_vph = value
        else:
            segment.freeflow_kph = value
        return {"ok": True, "kind": "update", "id": sid,
                "field": field, "value": value}

    def forecast(self, sid, hour):
        segment = self.registry.lookup(sid)
        if segment is None:
            return fail("NOT_FOUND")
        if segment.status == "CLOSED":
            return fail("SEGMENT_CLOSED")
        result = predict(segment, hour)
        if result["alert"]:
            self.journal.record(self._snapshot())
            self.alerts += 1
        return {"ok": True, "kind": "predict", "segment": segment,
                "hour": hour, "forecast": result}

    def rollback(self, steps):
        target, restored = self.journal.rollback(steps)
        if steps > 0 and restored == 0:
            return fail("NO_HISTORY")
        if restored:
            self.registry.restore(target["segments"])
            self.alerts = target["alerts"]
        return {"ok": True, "kind": "rollback",
                "requested": steps, "restored": restored}
