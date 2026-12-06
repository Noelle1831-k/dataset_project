"""Skill filtering, deterministic ordering and row formatting."""


def matches(session, skill, floor):
    if session.skill != skill:
        return False
    if session.priority < floor:
        return False
    return True


def order_rows(rows):
    return sorted(rows, key=lambda item: (-item.priority, item.minutes, item.sid))


def format_row(session):
    parts = [
        "ROW",
        session.sid,
        session.skill,
        str(session.minutes),
        str(session.logged),
        str(session.priority),
    ]
    return " ".join(parts)


def run_query(store, payload):
    skill, floor = payload
    hits = []
    for session in store.for_skill(skill):
        if matches(session, skill, floor):
            hits.append(session)
    ordered = order_rows(hits)
    lines = ["LIST " + str(len(ordered))]
    for session in ordered:
        lines.append(format_row(session))
    return lines


def list_all(store):
    ordered = order_rows(store.ordered())
    lines = ["LIST " + str(len(ordered))]
    for session in ordered:
        lines.append(format_row(session))
    return lines
