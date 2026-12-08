"""Predicate filtering, deterministic ordering, and top-K ranking."""

from domain import Frame, STATUSES
from lexer import ParseError, decode_int, decode_token

FILTER_KEYS = {
    "theme", "status", "tag", "min_width", "max_width", "min_height",
    "max_height", "min_rating", "max_rating", "min_area", "max_area",
    "sort", "order", "limit",
}
SORT_KEYS = {"id", "rating", "width", "height", "area"}
BOARD_KEYS = {"metric", "top"}


def decode_version(value: str) -> int:
    """Decode a non-negative journal version."""
    return decode_int(value, 0, 100000)


def parse_filter(pairs: dict[str, str]) -> dict[str, object]:
    """Validate FILTER arguments and build an integer-only predicate set."""
    for key in pairs:
        if key not in FILTER_KEYS:
            raise ParseError("ARG")
    criteria: dict[str, object] = {}
    if "theme" in pairs:
        criteria["theme"] = decode_token(pairs["theme"], 16)
    if "status" in pairs:
        if pairs["status"] not in STATUSES:
            raise ParseError("ARG")
        criteria["status"] = pairs["status"]
    if "tag" in pairs:
        criteria["tag"] = decode_token(pairs["tag"], 12)
    bounds = {
        "min_width": (1, 2000), "max_width": (1, 2000),
        "min_height": (1, 2000), "max_height": (1, 2000),
        "min_rating": (0, 100), "max_rating": (0, 100),
        "min_area": (1, 4000000), "max_area": (1, 4000000),
        "limit": (0, 100),
    }
    for key, (low, high) in bounds.items():
        if key in pairs:
            criteria[key] = decode_int(pairs[key], low, high)
    criteria["sort"] = pairs.get("sort", "id")
    if criteria["sort"] not in SORT_KEYS:
        raise ParseError("ARG")
    criteria["order"] = pairs.get("order", "asc")
    if criteria["order"] not in {"asc", "desc"}:
        raise ParseError("ARG")
    if "limit" not in criteria:
        criteria["limit"] = 50
    return criteria


def matches(frame: Frame, criteria: dict[str, object]) -> bool:
    """Check every supplied predicate with short-circuit conjunction."""
    if "theme" in criteria and frame.theme != criteria["theme"]:
        return False
    if "status" in criteria and frame.status != criteria["status"]:
        return False
    if "tag" in criteria and criteria["tag"] not in frame.tags:
        return False
    if "min_width" in criteria and frame.width < criteria["min_width"]:
        return False
    if "max_width" in criteria and frame.width > criteria["max_width"]:
        return False
    if "min_height" in criteria and frame.height < criteria["min_height"]:
        return False
    if "max_height" in criteria and frame.height > criteria["max_height"]:
        return False
    if "min_rating" in criteria and frame.rating < criteria["min_rating"]:
        return False
    if "max_rating" in criteria and frame.rating > criteria["max_rating"]:
        return False
    if "min_area" in criteria and frame.area < criteria["min_area"]:
        return False
    if "max_area" in criteria and frame.area > criteria["max_area"]:
        return False
    return True


def sort_value(frame: Frame, sort_key: str) -> object:
    """Resolve the selected primary sort token for one frame."""
    if sort_key == "id":
        return frame.frame_id
    if sort_key == "area":
        return frame.area
    return getattr(frame, sort_key)


def filter_frames(frames: list[Frame], criteria: dict[str, object]) -> list[Frame]:
    """Filter, stable-sort with an id tie-break, and cap the result."""
    selected = [frame for frame in frames if matches(frame, criteria)]
    selected.sort(key=lambda frame: frame.frame_id)
    sort_key = str(criteria["sort"])
    if sort_key != "id":
        selected.sort(key=lambda frame: sort_value(frame, sort_key),
                      reverse=criteria["order"] == "desc")
    elif criteria["order"] == "desc":
        selected.reverse()
    limit = int(criteria["limit"])
    return selected[:limit]


def parse_leaderboard(pairs: dict[str, str]) -> tuple[str, int]:
    """Validate leaderboard metric and top-K cardinality."""
    for key in pairs:
        if key not in BOARD_KEYS:
            raise ParseError("ARG")
    metric = pairs.get("metric", "rating")
    if metric not in {"rating", "area", "width", "height"}:
        raise ParseError("ARG")
    top = decode_int(pairs["top"], 1, 50) if "top" in pairs else 3
    return metric, top


def top_frames(frames: list[Frame], metric: str,
               top: int) -> list[tuple[int, Frame, int]]:
    """Rank by descending metric, then ascending id, and retain top K."""
    valued = [(frame, sort_value(frame, metric)) for frame in frames]
    valued.sort(key=lambda item: (-int(item[1]), item[0].frame_id))
    rows: list[tuple[int, Frame, int]] = []
    for position, (frame, value) in enumerate(valued[:top], start=1):
        rows.append((position, frame, int(value)))
    return rows
