"""Domain entities, frame invariants, and canonical metadata records."""

from lexer import ParseError, decode_int, decode_token

STATUS_ACTIVE = "active"
STATUS_RETIRED = "retired"
STATUSES = {STATUS_ACTIVE, STATUS_RETIRED}
MUTABLE_FIELDS = {"name", "theme", "width", "height", "rating", "status", "tags"}


class Frame:
    """One immutable-identity photo frame record."""

    def __init__(self, frame_id: str, name: str, theme: str, width: int,
                 height: int, rating: int, status: str, tags: list[str]) -> None:
        self.frame_id = frame_id
        self.name = name
        self.theme = theme
        self.width = width
        self.height = height
        self.rating = rating
        self.status = status
        self.tags = tags

    @property
    def area(self) -> int:
        """Return the exact pixel area of the frame."""
        return self.width * self.height

    def clone(self) -> "Frame":
        """Copy a frame so journal snapshots remain independent."""
        return Frame(self.frame_id, self.name, self.theme, self.width, self.height,
                     self.rating, self.status, list(self.tags))

    def record(self) -> str:
        """Render the canonical single-line frame record."""
        joined = ",".join(self.tags)
        return (f"FRAME id={self.frame_id} name={self.name} theme={self.theme} "
                f"width={self.width} height={self.height} rating={self.rating} "
                f"status={self.status} tags={joined}")


def make_id(value: str) -> str:
    """Validate the immutable frame identifier."""
    ident = decode_token(value, 16)
    if ident[0].isdigit():
        return ident
    if ident[0].isalpha():
        return ident
    raise ParseError("ARG")


def make_tags(raw: str) -> list[str]:
    """Parse, validate, deduplicate, and sort a comma-separated tag list."""
    if raw == "":
        return []
    parts = raw.split(",")
    if len(parts) > 8:
        raise ParseError("ARG")
    tags: list[str] = []
    for part in parts:
        tag = decode_token(part, 12)
        if tag not in tags:
            tags.append(tag)
    tags.sort()
    return tags


def build_frame(pairs: dict[str, str]) -> Frame:
    """Build a new frame from REGISTER arguments and enforce required fields."""
    required = ("id", "name", "theme", "width", "height", "rating")
    for field in required:
        if field not in pairs:
            raise ParseError("ARG")
    extra = set(pairs) - set(required) - {"status", "tags"}
    if extra:
        raise ParseError("ARG")
    status = pairs.get("status", STATUS_ACTIVE)
    if status not in STATUSES:
        raise ParseError("ARG")
    return Frame(
        make_id(pairs["id"]),
        decode_token(pairs["name"], 24),
        decode_token(pairs["theme"], 16),
        decode_int(pairs["width"], 1, 2000),
        decode_int(pairs["height"], 1, 2000),
        decode_int(pairs["rating"], 0, 100),
        status,
        make_tags(pairs.get("tags", "")),
    )


def apply_update(frame: Frame, pairs: dict[str, str]) -> Frame:
    """Return a validated copy of a frame with the requested mutable changes."""
    if "id" not in pairs or set(pairs) - {"id"} - MUTABLE_FIELDS:
        raise ParseError("ARG")
    if len(pairs) == 1:
        raise ParseError("ARG")
    changed = frame.clone()
    if "name" in pairs:
        changed.name = decode_token(pairs["name"], 24)
    if "theme" in pairs:
        changed.theme = decode_token(pairs["theme"], 16)
    if "width" in pairs:
        changed.width = decode_int(pairs["width"], 1, 2000)
    if "height" in pairs:
        changed.height = decode_int(pairs["height"], 1, 2000)
    if "rating" in pairs:
        changed.rating = decode_int(pairs["rating"], 0, 100)
    if "status" in pairs:
        if pairs["status"] not in STATUSES:
            raise ParseError("ARG")
        changed.status = pairs["status"]
    if "tags" in pairs:
        changed.tags = make_tags(pairs["tags"])
    return changed
