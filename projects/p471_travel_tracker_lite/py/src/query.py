"""Read-only filtering, ordering and rendering of trip rows."""

from store import status_of, is_flagged

MODES = ("ALL", "PAST", "FUTURE", "ACTIVE", "FLAGGED")


def normalize_mode(text):
    """Accept only the five documented filter names (case sensitive)."""
    if text in MODES:
        return text
    return None


def matches(trip, mode):
    if mode == "ALL":
        return True
    if mode == "FLAGGED":
        return is_flagged(trip)
    return status_of(trip) == mode


def sort_key(trip):
    return (trip["start"], trip["end"], trip["id"])


def select_trips(store, mode):
    """Filter then stable-sort by the documented three-part key."""
    chosen = [trip for trip in store["trips"] if matches(trip, mode)]
    chosen.sort(key=sort_key)
    return chosen


def format_acts(trip):
    if len(trip["acts"]) == 0:
        return "-"
    return ",".join(trip["acts"])


def format_trip(trip):
    return (
        f"TRIP {trip['id']} {trip['dest']} {trip['start']} {trip['end']} "
        f"{status_of(trip)} {trip['budget']} {trip['score']} "
        f"{len(trip['acts'])} {format_acts(trip)}"
    )


def render_list(store, mode):
    """Produce the full LIST block including its trailing count line."""
    lines = [format_trip(trip) for trip in select_trips(store, mode)]
    lines.append(f"COUNT {len(lines)}")
    return lines
