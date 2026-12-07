"""Meeting containers, cloning and deterministic lookup."""

MAX_MEETINGS = 64


def new_catalog():
    return {"meetings": []}


def clone_meeting(meeting):
    return {
        "id": meeting["id"],
        "date": meeting["date"],
        "title": meeting["title"],
        "closed": meeting["closed"],
        "attendees": [dict(a) for a in meeting["attendees"]],
        "notes": [dict(n) for n in meeting["notes"]],
    }


def clone_catalog(catalog):
    copied = []
    for meeting in catalog["meetings"]:
        copied.append(clone_meeting(meeting))
    return {"meetings": copied}


def find_meeting(catalog, meeting_id):
    for meeting in catalog["meetings"]:
        if meeting["id"] == meeting_id:
            return meeting
    return None


def create_meeting(catalog, meeting_id, date, title):
    meeting = {
        "id": meeting_id,
        "date": date,
        "title": title,
        "closed": False,
        "attendees": [],
        "notes": [],
    }
    catalog["meetings"].append(meeting)
    return meeting


def attendee_total(meeting):
    total = 0
    for attendee in meeting["attendees"]:
        total += attendee["weight"]
    return total


def note_totals(meeting):
    minutes = 0
    duration = 0
    for note in meeting["notes"]:
        minutes += note["minutes"]
        duration += note["duration"]
    return minutes, duration


def status_text(meeting):
    return "CLOSED" if meeting["closed"] else "OPEN"
