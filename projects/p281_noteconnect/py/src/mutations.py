"""Mutation commands and exact inverse replay."""

from history import Action


def add_note(store, history, note_id, title, tag, score):
    if store.find(note_id) is not None:
        return False, "ERR EXISTS"
    if not store.add_note(note_id, title, tag, score):
        return False, "ERR FULL"
    history.push(Action("ADD", note_id=note_id))
    return True, "OK ADD %d" % note_id


def update_note(store, history, note_id, title, tag, score):
    note = store.find(note_id)
    if note is None:
        return False, "ERR NOT_FOUND"
    history.push(Action("UPDATE", note_id=note_id, title=note.title, tag=note.tag, score=note.score))
    note.title = title
    note.tag = tag
    note.score = score
    return True, "OK UPDATE %d" % note_id


def delete_note(store, history, note_id):
    note = store.find(note_id)
    if note is None:
        return False, "ERR NOT_FOUND"
    removed = store.remove_note(note_id)
    history.push(Action("DELETE", note_id=note_id, title=note.title, tag=note.tag,
                        score=note.score, neighbors=removed))
    return True, "OK DELETE %d %d" % (note_id, len(removed))


def link_notes(store, history, first, second):
    if store.find(first) is None or store.find(second) is None:
        return False, "ERR NOT_FOUND"
    if first == second:
        return False, "ERR SELF"
    if store.has_link(first, second):
        return False, "ERR LINK_EXISTS"
    if not store.add_link(first, second):
        return False, "ERR FULL"
    history.push(Action("LINK", a=first, b=second))
    return True, "OK LINK %d %d" % (first, second)


def unlink_notes(store, history, first, second):
    if store.find(first) is None or store.find(second) is None:
        return False, "ERR NOT_FOUND"
    if first == second:
        return False, "ERR SELF"
    if not store.has_link(first, second):
        return False, "ERR NO_LINK"
    if not store.remove_link(first, second):
        return False, "ERR NO_LINK"
    history.push(Action("UNLINK", a=first, b=second))
    return True, "OK UNLINK %d %d" % (first, second)


def undo(store, history):
    action = history.pop()
    if action is None:
        return False, "ERR EMPTY_HISTORY"
    if action.kind == "ADD":
        store.remove_note(action.id)
        return True, "OK UNDO ADD %d" % action.id
    if action.kind == "UPDATE":
        note = store.find(action.id)
        if note is not None:
            note.title = action.title
            note.tag = action.tag
            note.score = action.score
        return True, "OK UNDO UPDATE %d" % action.id
    if action.kind == "DELETE":
        store.add_note(action.id, action.title, action.tag, action.score)
        for neighbor in action.neighbors:
            store.add_link(action.id, neighbor)
        return True, "OK UNDO DELETE %d" % action.id
    if action.kind == "LINK":
        store.remove_link(action.a, action.b)
        return True, "OK UNDO LINK %d %d" % (action.a, action.b)
    store.add_link(action.a, action.b)
    return True, "OK UNDO UNLINK %d %d" % (action.a, action.b)
