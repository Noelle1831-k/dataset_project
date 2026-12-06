"""State transitions for note creation, editing, deletion, and bulk scoring."""

from parser import is_token, parse_int, parse_lang
from store import Note


def _note_fields(ident, title, lang, topic, score, lines):
    if len(ident) > 32 or not is_token(ident):
        return None, "VALUE"
    if not is_token(title) or not is_token(topic):
        return None, "VALUE"
    if lang not in ("py", "js", "cpp", "c", "java", "go", "rust", "ts"):
        return None, "VALUE"
    return Note(ident, title, lang, topic, score, lines), None


def add_note(store, parts):
    if len(parts) != 7:
        return "ERR ARGS", None
    ident, title, lang, topic = parts[1], parts[2], parts[3], parts[4]
    score, err1 = parse_int(parts[5], 0, 100)
    lines, err2 = parse_int(parts[6], 1, 1000000)
    if err1 or err2:
        return "ERR VALUE", None
    note, err3 = _note_fields(ident, title, lang, topic, score, lines)
    if err3:
        return f"ERR {err3}", None
    failure = store.add(note)
    if failure:
        return f"ERR {failure}", None
    record = {"kind": "ADD", "id": ident}
    return f"OK ADD {ident} {store.count()}", record


def update_note(store, parts):
    if len(parts) != 4:
        return "ERR ARGS", None
    ident = parts[1]
    score, err1 = parse_int(parts[2], 0, 100)
    lines, err2 = parse_int(parts[3], 1, 1000000)
    if err1 or err2 or not is_token(ident):
        return "ERR VALUE", None
    note = store.get(ident)
    if note is None:
        return "ERR NOT_FOUND", None
    old_score, old_lines = note.score, note.lines
    note.score, note.lines = score, lines
    record = {"kind": "UPDATE", "id": ident,
              "old_score": old_score, "old_lines": old_lines}
    return f"OK UPDATE {ident} {old_score} {score}", record


def delete_note(store, parts):
    if len(parts) != 2:
        return "ERR ARGS", None
    ident = parts[1]
    if not is_token(ident):
        return "ERR VALUE", None
    note = store.remove(ident)
    if note is None:
        return "ERR NOT_FOUND", None
    record = {"kind": "DEL", "id": ident, "note": note}
    return f"OK DEL {ident} {store.count()}", record


def batch_update(store, parts):
    if len(parts) != 3:
        return "ERR ARGS", None
    lang, err1 = parse_lang(parts[1], False)
    delta, err2 = parse_int(parts[2], -100, 100)
    if err1 or err2:
        return "ERR VALUE", None
    changes = []
    for note in store.ordered():
        if note.lang != lang:
            continue
        candidate = note.score + delta
        if candidate < 0:
            candidate = 0
        if candidate > 100:
            candidate = 100
        if candidate != note.score:
            changes.append((note.id, note.score))
            note.score = candidate
    record = {"kind": "BATCH", "id": "*", "changes": changes}
    return f"OK BATCH {len(changes)} {store.count()}", record
