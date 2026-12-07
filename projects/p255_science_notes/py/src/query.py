from store import format_note


def find_notes(store, tag):
    matches = []
    for note in store["notes"].values():
        if note["tag"] == tag:
            matches.append(note)
    matches.sort(key=lambda item: item["id"])
    return matches


def notes_in_book(store, book_id):
    result = []
    for note in store["notes"].values():
        if note["book"] == book_id:
            result.append(note)
    result.sort(key=lambda item: (-item["score"], item["id"]))
    return result


def render_notes(notes, limit=None):
    lines = []
    count = 0
    for note in notes:
        if limit is not None and count >= limit:
            break
        lines.append(format_note(note))
        count += 1
    lines.append("END {0}".format(count))
    return "\n".join(lines)
