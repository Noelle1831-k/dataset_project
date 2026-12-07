import parser
import history


def duration_of(clip):
    return clip["end"] - clip["start"]


def add_clip(store, clip_id, source, start_text, end_text):
    if not parser.valid_token(clip_id, 32):
        return "ERR ARG"
    if not parser.valid_token(source, 64):
        return "ERR ARG"
    start = parser.parse_int(start_text)
    end = parser.parse_int(end_text)
    if start is None or end is None:
        return "ERR ARG"
    if not parser.in_range(start, 0, parser.MAX_MS):
        return "ERR RANGE"
    if not parser.in_range(end, 0, parser.MAX_MS):
        return "ERR RANGE"
    if end <= start:
        return "ERR RANGE"
    if store.has(clip_id):
        return "ERR DUP"
    clip = {"id": clip_id, "source": source, "start": start, "end": end}
    store.put(clip)
    history.record_add(store, clip_id)
    return "OK " + clip_id + " " + str(duration_of(clip))


def trim_clip(store, clip_id, start_text, end_text):
    if not parser.valid_token(clip_id, 32):
        return "ERR ARG"
    start = parser.parse_int(start_text)
    end = parser.parse_int(end_text)
    if start is None or end is None:
        return "ERR ARG"
    if not parser.in_range(start, 0, parser.MAX_MS):
        return "ERR RANGE"
    if not parser.in_range(end, 0, parser.MAX_MS):
        return "ERR RANGE"
    if end <= start:
        return "ERR RANGE"
    old = store.get(clip_id)
    if old is None:
        return "ERR NOTFOUND"
    if start < old["start"] or end > old["end"]:
        return "ERR RANGE"
    history.record_change(store, history.ACT_TRIM, old)
    old["start"] = start
    old["end"] = end
    return "OK " + clip_id + " " + str(duration_of(old))


def delete_clip(store, clip_id):
    if not parser.valid_token(clip_id, 32):
        return "ERR ARG"
    old = store.get(clip_id)
    if old is None:
        return "ERR NOTFOUND"
    history.record_change(store, history.ACT_DELETE, old)
    store.remove(clip_id)
    return "OK " + clip_id
