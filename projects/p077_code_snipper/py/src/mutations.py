"""State transitions for ADD / UPDATE / DEL with invariant checks."""

from parser import decode_body, parse_tags, valid_lang, valid_title
from store import Snippet

FIELDS = ("lang", "tags", "title", "body")


def add(store, history, sid, lang, tags_text, title, body_text):
    """Create a snippet; returns (payload, error_code)."""
    if store.has(sid):
        return None, "DUP_ID"
    if store.is_full():
        return None, "FULL"
    tags = parse_tags(tags_text)
    if tags is None:
        return None, "TAGS"
    if not valid_title(title):
        return None, "TITLE"
    lines = decode_body(body_text)
    if lines is None:
        return None, "BODY"
    snippet = Snippet(sid, lang, tags, lines, title)
    store.put(snippet)
    history.record_add(sid)
    return {"id": sid, "lines": snippet.line_count()}, None


def update(store, history, sid, field, value):
    """Replace one field of an existing snippet."""
    snippet = store.get(sid)
    if snippet is None:
        return None, "NO_ID"
    if field not in FIELDS:
        return None, "FIELD"
    before = snippet.snapshot()
    old_lang = snippet.lang
    if field == "lang":
        if not valid_lang(value):
            return None, "LANG"
        snippet.lang = value
        store.reindex(snippet, old_lang)
    elif field == "tags":
        tags = parse_tags(value)
        if tags is None:
            return None, "TAGS"
        snippet.tags = tags
    elif field == "title":
        if not valid_title(value):
            return None, "TITLE"
        snippet.title = value
    else:
        lines = decode_body(value)
        if lines is None:
            return None, "BODY"
        snippet.body = lines
    snippet.revs = before["revs"] + 1
    history.record_update(sid, before)
    return {"id": sid, "field": field}, None


def delete(store, history, sid):
    """Remove a snippet and remember the prior snapshot."""
    snippet = store.get(sid)
    if snippet is None:
        return None, "NO_ID"
    before = snippet.snapshot()
    store.remove(sid)
    history.record_delete(sid, before)
    return {"id": sid}, None
