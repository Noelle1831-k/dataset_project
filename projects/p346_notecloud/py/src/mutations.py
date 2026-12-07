"""State transitions for notebooks and notes, including undo requests."""

from parser import MAX_TITLE_LEN, is_ident, parse_int, parse_tags
from store import MAX_NOTEBOOKS, Notebook, Note


def cmd_nb(state, args):
    if len(args) != 3:
        return ["ERR SYNTAX"]
    nb_id = args[0]
    name = args[1]
    capacity = parse_int(args[2], 1, 200)
    if not is_ident(nb_id) or not is_ident(name, MAX_TITLE_LEN) or capacity is None:
        return ["ERR ARG"]
    if state.get_notebook(nb_id) is not None:
        return ["ERR DUP"]
    if len(state.notebooks) >= MAX_NOTEBOOKS:
        return ["ERR CAP"]
    state.add_notebook(Notebook(nb_id, name, capacity))
    state.rev += 1
    return ["OK NB %s %d" % (nb_id, capacity)]


def cmd_note(state, history, args):
    if len(args) != 6:
        return ["ERR SYNTAX"]
    nb_id, note_id, title = args[0], args[1], args[2]
    body_len = parse_int(args[3], 0, 100000)
    score = parse_int(args[4], 0, 1000)
    tags = parse_tags(args[5])
    if not is_ident(note_id) or not is_ident(title, MAX_TITLE_LEN):
        return ["ERR ARG"]
    if body_len is None or score is None or tags is None:
        return ["ERR ARG"]
    notebook = state.get_notebook(nb_id)
    if notebook is None:
        return ["ERR NOENT"]
    if state.has_note(note_id):
        return ["ERR DUP"]
    if notebook.note_count >= notebook.capacity:
        return ["ERR CAP"]
    if history.is_full():
        return ["ERR CAP"]
    note = Note(note_id, nb_id, title, body_len, score, tags, False)
    state.add_note(note)
    history.push_create(note.clone())
    state.rev += 1
    return ["OK NOTE %s %s %d" % (note_id, nb_id, notebook.note_count)]


def cmd_edit(state, history, args):
    if len(args) != 4:
        return ["ERR SYNTAX"]
    note_id = args[0]
    body_len = parse_int(args[1], 0, 100000)
    score = parse_int(args[2], 0, 1000)
    tags = parse_tags(args[3])
    if not is_ident(note_id):
        return ["ERR ARG"]
    if body_len is None or score is None or tags is None:
        return ["ERR ARG"]
    note = state.get_note(note_id)
    if note is None:
        return ["ERR NOENT"]
    if history.is_full():
        return ["ERR CAP"]
    before = note.clone()
    note.body_len = body_len
    note.score = score
    note.tags = tags
    note.synced = False
    history.push_edit(before)
    state.rev += 1
    return ["OK EDIT %s %d %d %d" % (note_id, body_len, score, len(tags))]


def cmd_del(state, history, args):
    if len(args) != 1:
        return ["ERR SYNTAX"]
    note_id = args[0]
    if not is_ident(note_id):
        return ["ERR ARG"]
    note = state.get_note(note_id)
    if note is None:
        return ["ERR NOENT"]
    if history.is_full():
        return ["ERR CAP"]
    notebook = state.get_notebook(note.nb_id)
    before = note.clone()
    state.remove_note(note_id)
    history.push_delete(before)
    state.rev += 1
    return ["OK DEL %s %d" % (note_id, notebook.note_count)]


def cmd_undo(state, history, args):
    if len(args) != 1:
        return ["ERR SYNTAX"]
    count = parse_int(args[0], 1, 1000)
    if count is None:
        return ["ERR ARG"]
    if count > history.depth():
        return ["ERR UNDO"]
    history.undo(count, state)
    return ["OK UNDO %d %d" % (count, state.rev)]


def cmd_sync(state, args):
    if len(args) != 0:
        return ["ERR SYNTAX"]
    dirty = 0
    notes = state.alive_notes()
    for note in notes:
        if not note.synced:
            dirty += 1
            note.synced = True
    state.rev += 1
    return ["SYNC rev=%d dirty=%d bytes=%d notes=%d"
            % (state.rev, dirty, state.total_bytes(), len(notes))]
