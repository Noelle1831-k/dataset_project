"""Travel entities, fixed domain constants, and invariant checks."""
from lexer import decode_int, decode_word

REFERENCE_YEAR = 2026
ACTIVITIES = ("beach", "city", "nature", "food", "culture")
TRIP_FIELDS = ("id", "dest", "year", "days", "cost", "rating", "activity", "photos")
CHANGE_FIELDS = ("dest", "year", "days", "cost", "rating", "activity", "photos")


class Trip:
    """Immutable-in-practice trip record used by registry and journal snapshots."""
    __slots__ = ("id", "dest", "year", "days", "cost", "rating", "activity", "photos")

    def __init__(self, id, dest, year, days, cost, rating, activity, photos):
        self.id = id
        self.dest = dest
        self.year = year
        self.days = days
        self.cost = cost
        self.rating = rating
        self.activity = activity
        self.photos = photos

    def copy(self):
        """Return an independent snapshot for undo history."""
        return Trip(self.id, self.dest, self.year, self.days, self.cost,
                    self.rating, self.activity, self.photos)

    def status(self):
        """Classify a trip against the fixed reference year."""
        return "past" if self.year < REFERENCE_YEAR else "future"


def _check_values(values):
    ident, err = decode_word(values["id"], 24)
    if err:
        return err
    dest, err = decode_word(values["dest"], 24)
    if err:
        return err
    year, err = decode_int(values["year"], 1900, 2100)
    if err:
        return err
    days, err = decode_int(values["days"], 1, 365)
    if err:
        return err
    cost, err = decode_int(values["cost"], 0, 100000000)
    if err:
        return err
    rating, err = decode_int(values["rating"], 0, 10000)
    if err:
        return err
    if values["activity"] not in ACTIVITIES:
        return "BAD_ARG"
    photos, err = decode_int(values.get("photos", "0"), 0, 999)
    if err:
        return err
    values.update({"id": ident, "dest": dest, "year": year, "days": days,
                   "cost": cost, "rating": rating, "photos": photos})
    return ""


def build_trip(fields):
    """Create a validated trip from required ADD fields."""
    missing = [name for name in TRIP_FIELDS if name not in fields and name != "photos"]
    if missing:
        return None, "MISSING_ARG"
    extra = [name for name in fields if name not in TRIP_FIELDS]
    if extra:
        return None, "BAD_ARG"
    values = dict(fields)
    error = _check_values(values)
    if error:
        return None, error
    return Trip(**{name: values[name] for name in TRIP_FIELDS}), ""


def apply_changes(trip, fields):
    """Validate and apply a partial UPDATE, returning a fresh trip."""
    if not fields:
        return None, "MISSING_ARG"
    extra = [name for name in fields if name not in CHANGE_FIELDS]
    if extra:
        return None, "BAD_ARG"
    values = {"id": trip.id, "dest": trip.dest, "year": str(trip.year),
              "days": str(trip.days), "cost": str(trip.cost),
              "rating": str(trip.rating), "activity": trip.activity,
              "photos": str(trip.photos)}
    values.update(fields)
    error = _check_values(values)
    if error:
        return None, error
    return Trip(**{name: values[name] for name in TRIP_FIELDS}), ""
