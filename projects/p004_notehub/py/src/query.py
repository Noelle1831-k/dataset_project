"""Multi-predicate scans and deterministic note listings."""

from parser import is_token, parse_int, parse_lang


def validate_query(parts):
    if len(parts) != 5:
        return None, "ARGS"
    lang, err1 = parse_lang(parts[1], True)
    topic = parts[2]
    if topic != "*" and not is_token(topic):
        return None, "VALUE"
    low, err2 = parse_int(parts[3], 0, 100)
    high, err3 = parse_int(parts[4], 0, 100)
    if err1 or err2 or err3:
        return None, "VALUE"
    if low > high:
        return None, "VALUE"
    return (lang, topic, low, high), None


def select_notes(store, lang, topic, low, high):
    result = []
    for note in store.ordered():
        if lang != "*" and note.lang != lang:
            continue
        if topic != "*" and note.topic != topic:
            continue
        if note.score < low or note.score > high:
            continue
        result.append(note)
    return result


def render_query(store, parts):
    spec, err = validate_query(parts)
    if err:
        return f"ERR {err}"
    lang, topic, low, high = spec
    notes = select_notes(store, lang, topic, low, high)
    notes.sort(key=lambda note: (-note.score, note.id))
    lines = [f"OK QUERY {len(notes)}"]
    for note in notes:
        lines.append(note.render())
    lines.append(f"END {len(notes)}")
    return "\n".join(lines)
