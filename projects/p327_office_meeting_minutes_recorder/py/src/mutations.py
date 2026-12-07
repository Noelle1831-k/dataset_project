"""State transitions for meetings, attendees and notes."""

import store

MAX_ATTENDEES = 16
MAX_NOTES = 24


def set_meeting(catalog, meeting_id, date, title):
    existing = store.find_meeting(catalog, meeting_id)
    if existing is not None:
        existing["date"] = date
        existing["title"] = title
        return {"err": None, "created": False}
    if len(catalog["meetings"]) >= store.MAX_MEETINGS:
        return {"err": "CAPACITY"}
    store.create_meeting(catalog, meeting_id, date, title)
    return {"err": None, "created": True}


def join_meeting(catalog, meeting_id, name, role, weight):
    meeting = store.find_meeting(catalog, meeting_id)
    if meeting is None:
        return {"err": "NOT_FOUND"}
    if meeting["closed"]:
        return {"err": "CLOSED"}
    for attendee in meeting["attendees"]:
        if attendee["name"] == name:
            return {"err": "DUPLICATE"}
    if len(meeting["attendees"]) >= MAX_ATTENDEES:
        return {"err": "CAPACITY"}
    meeting["attendees"].append({"name": name, "role": role, "weight": weight})
    return {"err": None, "count": len(meeting["attendees"])}


def add_note(catalog, meeting_id, topic, minutes, duration):
    meeting = store.find_meeting(catalog, meeting_id)
    if meeting is None:
        return {"err": "NOT_FOUND"}
    if meeting["closed"]:
        return {"err": "CLOSED"}
    for note in meeting["notes"]:
        if note["topic"] == topic:
            return {"err": "DUPLICATE"}
    if len(meeting["notes"]) >= MAX_NOTES:
        return {"err": "CAPACITY"}
    meeting["notes"].append({
        "topic": topic,
        "minutes": minutes,
        "duration": duration,
    })
    return {"err": None, "count": len(meeting["notes"])}


def close_meeting(catalog, meeting_id, score_fn):
    meeting = store.find_meeting(catalog, meeting_id)
    if meeting is None:
        return {"err": "NOT_FOUND"}
    if meeting["closed"]:
        return {"err": "CLOSED"}
    meeting["closed"] = True
    return {"err": None, "score": score_fn(meeting)}
