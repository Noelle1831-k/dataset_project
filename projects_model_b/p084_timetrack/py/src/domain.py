"""Domain constants, immutable activities, and ordering helpers."""

from dataclasses import dataclass

MIN_MINUTES = 1
MAX_MINUTES = 1440
MAX_ACTIVE = 2000
MAX_PERIOD = 1000000
MAX_LIMIT = 10000
MAX_ROLLBACK = 1000

SORT_FIELDS = ("id", "minutes", "category")
ORDERS = ("asc", "desc")


@dataclass(frozen=True)
class Activity:
    """A single active time-log entry."""

    ident: str
    category: str
    minutes: int


def build_activity(ident, category, minutes):
    """Construct a validated activity after lexical checks."""
    return Activity(ident, category, minutes)


def direction_for(order):
    """Convert an order token to a numeric direction."""
    return 1 if order == "asc" else -1


def tie_ident(activity):
    """Return the canonical secondary sort key."""
    return activity.ident


def category_order(category):
    """Return a locale-independent category ordering key."""
    return category


def canonical_row(activity):
    """Render an activity in the query row format."""
    return f"ROW {activity.ident} {activity.category} {activity.minutes}"
