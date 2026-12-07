"""Domain entities, vocabularies and invariant validation for EventPlanner."""
from dataclasses import dataclass

CATEGORIES = ("caterer", "decorator", "entertainment", "photographer")
EVENT_TYPES = ("conference", "party", "wedding")
SORT_MODES = ("fee", "rating", "id")
VENUES_MAX = 20
JOURNAL_LIMIT = 64

MONTH_LENGTHS = (31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31)


@dataclass(frozen=True)
class Event:
    """A planned event with a fixed budget and category preferences."""

    eid: str
    etype: str
    guests: int
    budget: int
    date: int
    venue: str
    prefs: tuple


@dataclass(frozen=True)
class Vendor:
    """A vendor offer: category, fee in cents, capacity and rating."""

    vid: str
    category: str
    fee: int
    capacity: int
    rating: int


@dataclass(frozen=True)
class Booking:
    """A confirmed event/vendor allocation."""

    eid: str
    vid: str
    category: str
    fee: int


def days_in_month(year, month):
    """Return the calendar length of a month, honouring leap years."""
    if month == 2 and (year % 400 == 0 or (year % 4 == 0 and year % 100 != 0)):
        return 29
    return MONTH_LENGTHS[month - 1]


def decode_date(text):
    """Decode and calendar-check a YYYYMMDD date literal."""
    if len(text) != 8 or not text.isascii() or not text.isdigit():
        return 0, "ERR TYPE"
    year = int(text[0:4])
    month = int(text[4:6])
    day = int(text[6:8])
    if year < 2000 or year > 2099 or month < 1 or month > 12:
        return 0, "ERR RANGE"
    if day < 1 or day > days_in_month(year, month):
        return 0, "ERR RANGE"
    return int(text), None


def ordered_prefs(prefs):
    """Canonicalise preferences into the fixed category order."""
    return tuple(cat for cat in CATEGORIES if cat in prefs)


def build_event(values, lexer):
    """Validate REGISTER key/value input and build an Event."""
    err = lexer.check_keys(values, ("TYPE", "GUESTS", "BUDGET", "DATE", "VENUE"),
                           ("PREFS",))
    if err is not None:
        return None, err
    etype, err = lexer.decode_enum(values["TYPE"], EVENT_TYPES)
    if err is not None:
        return None, err
    guests, err = lexer.decode_int(values["GUESTS"], 1, 10000)
    if err is not None:
        return None, err
    budget, err = lexer.decode_int(values["BUDGET"], 1, 100000000)
    if err is not None:
        return None, err
    date, err = decode_date(values["DATE"])
    if err is not None:
        return None, err
    venue = values["VENUE"]
    if len(venue) > VENUES_MAX:
        return None, "ERR ARG"
    prefs = ()
    if "PREFS" in values:
        prefs, err = lexer.decode_cats(values["PREFS"], CATEGORIES)
        if err is not None:
            return None, err
        prefs = ordered_prefs(prefs)
    return Event("", etype, guests, budget, date, venue, prefs), None


def build_vendor(values, lexer):
    """Validate VENDOR key/value input and build a Vendor."""
    err = lexer.check_keys(values, ("CAT", "FEE", "CAP", "RATING"))
    if err is not None:
        return None, err
    category, err = lexer.decode_enum(values["CAT"], CATEGORIES)
    if err is not None:
        return None, err
    fee, err = lexer.decode_int(values["FEE"], 0, 100000000)
    if err is not None:
        return None, err
    capacity, err = lexer.decode_int(values["CAP"], 0, 10000)
    if err is not None:
        return None, err
    rating, err = lexer.decode_int(values["RATING"], 0, 100)
    if err is not None:
        return None, err
    return Vendor("", category, fee, capacity, rating), None


def score_vendor(event, vendor):
    """Compute the integer 0..100 fit score for one vendor."""
    allowance = event.budget // len(CATEGORIES)
    budget_fit = 100 if vendor.fee <= allowance else (allowance * 100) // max(vendor.fee, 1)
    cap_fit = 100 if vendor.capacity >= event.guests else (vendor.capacity * 100) // event.guests
    return (budget_fit * 30 + cap_fit * 30 + vendor.rating * 40) // 100
