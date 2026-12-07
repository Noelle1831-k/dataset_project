"""Meeting record entity, field bounds and lifecycle invariants."""

from dataclasses import dataclass, replace

from lexer import InputError, parse_date, parse_int, valid_name

STATUSES = ("draft", "held", "closed")
MUTABLE_FIELDS = {
    "title", "dept", "owner", "date", "duration", "attendees",
    "actions", "decisions", "status",
}
REGISTER_KEYS = ("id", "title", "dept", "date", "duration", "attendees")


@dataclass
class MeetingRecord:
    """One meeting-minutes record in the indexed repository."""

    id: str
    title: str
    dept: str
    owner: str
    date: int
    duration: int
    attendees: int
    actions: int
    decisions: int
    status: str = "draft"
    version: int = 1

    def clone(self) -> "MeetingRecord":
        """Return an independent snapshot."""
        return replace(self)

    def score(self) -> int:
        """Exact, non-negative effectiveness score."""
        return (600 * self.actions + 400 * self.decisions + 25 * self.attendees) * 1000 // (self.duration + 30)

    def density(self) -> int:
        """Actionable items per minute in basis points."""
        return self.actions * 10000 // self.duration

    def row(self) -> str:
        """Render canonical ROW text."""
        return (
            f"ROW id={self.id} title={self.title} dept={self.dept} owner={self.owner} "
            f"date={self.date:08d} duration={self.duration} attendees={self.attendees} "
            f"actions={self.actions} decisions={self.decisions} status={self.status} "
            f"version={self.version} score={self.score()}"
        )

    def detail(self) -> str:
        """Render canonical detail fields without a ROW prefix."""
        return (
            f"id={self.id} title={self.title} dept={self.dept} owner={self.owner} "
            f"date={self.date:08d} duration={self.duration} attendees={self.attendees} "
            f"actions={self.actions} decisions={self.decisions} status={self.status} "
            f"version={self.version}"
        )


def parse_field(name: str, text: str):
    """Decode one typed field value."""
    if name == "id":
        return valid_name(text, 16)
    if name == "title":
        return valid_name(text, 32)
    if name == "dept":
        return valid_name(text, 24)
    if name == "owner":
        return valid_name(text, 24)
    if name == "date":
        return parse_date(text)
    if name == "duration":
        return parse_int(text, 1, 1440)
    if name == "attendees":
        return parse_int(text, 1, 500)
    if name == "actions" or name == "decisions":
        return parse_int(text, 0, 100000)
    if name == "status":
        if text not in STATUSES:
            raise InputError("ARG", "bad-status")
        return text
    raise InputError("ARG", "unknown-field")


def build_record(args: dict) -> MeetingRecord:
    """Build a fresh draft record from REGISTER arguments."""
    unknown = set(args) - set(REGISTER_KEYS) - {"owner", "actions", "decisions"}
    if unknown:
        raise InputError("ARG", "unknown-register-field")
    for key in REGISTER_KEYS:
        if key not in args:
            raise InputError("ARG", "missing-field")
    values = {key: parse_field(key, args[key]) for key in REGISTER_KEYS}
    return MeetingRecord(
        id=values["id"],
        title=values["title"],
        dept=values["dept"],
        owner=valid_name(args.get("owner", "na"), 24),
        date=values["date"],
        duration=values["duration"],
        attendees=values["attendees"],
        actions=parse_int(args.get("actions", "0"), 0, 100000),
        decisions=parse_int(args.get("decisions", "0"), 0, 100000),
    )


def apply_update(record: MeetingRecord, args: dict) -> MeetingRecord:
    """Validate and atomically apply an amendment."""
    if record.status == "closed":
        raise InputError("LOCKED", "closed-record")
    changes = {}
    for key, text in args.items():
        if key == "id":
            raise InputError("ARG", "id-immutable")
        if key not in MUTABLE_FIELDS:
            raise InputError("ARG", "unknown-update-field")
        changes[key] = parse_field(key, text)
    if not changes:
        raise InputError("ARG", "no-update-fields")
    if "status" in changes:
        nxt = changes["status"]
        if record.status == "draft" and nxt == "held":
            pass
        elif record.status == "held" and nxt == "closed":
            pass
        else:
            raise InputError("TRANSITION", "status-order")
    return replace(record, version=record.version + 1, **changes)
