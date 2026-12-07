def new_store():
    return {"books": {}, "notes": {}}


def find_book(store, book_id):
    return store["books"].get(book_id)


def find_note(store, note_id):
    return store["notes"].get(note_id)


def add_book(store, book_id, subject):
    store["books"][book_id] = {"id": book_id, "subject": subject, "count": 0}
    return store["books"][book_id]


def add_note(store, note_id, book_id, tag, score, text):
    note = {"id": note_id, "book": book_id, "tag": tag,
            "score": score, "marked": 0, "text": text}
    store["notes"][note_id] = note
    store["books"][book_id]["count"] += 1
    return note


def remove_note(store, note_id):
    note = store["notes"].pop(note_id)
    if note["book"] in store["books"]:
        store["books"][note["book"]]["count"] -= 1
    return note


def clone_store(store):
    books = {}
    for key, value in store["books"].items():
        books[key] = {"id": value["id"], "subject": value["subject"],
                      "count": value["count"]}
    notes = {}
    for key, value in store["notes"].items():
        notes[key] = dict(value)
    return {"books": books, "notes": notes}


def format_note(note):
    return "NOTE {0} {1} {2} {3} {4} {5}".format(
        note["id"], note["book"], note["score"], note["tag"],
        note["marked"], note["text"])
