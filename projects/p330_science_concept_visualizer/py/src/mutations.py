"""Create, update, delete and link state transitions with validation."""

from parser import (normalize_domain, split_tags, is_valid_id, is_word,
                    int_in_range, TITLE_MAX_LEN)
from store import Scene

UPD_FIELDS = ("duration", "layers", "complexity", "title", "tags", "domain")


def add_scene(store, hist, args):
    if len(args) != 7:
        return "ERR BAD_ARGS"
    sid, domain_tok, title, dur_tok, lay_tok, cmp_tok, tags_tok = args
    if not is_valid_id(sid):
        return "ERR BAD_ID"
    if store.has(sid):
        return "ERR DUP_ID"
    domain = normalize_domain(domain_tok)
    if domain is None:
        return "ERR BAD_DOMAIN"
    if not is_word(title, TITLE_MAX_LEN):
        return "ERR BAD_TITLE"
    duration, err = int_in_range(dur_tok, 100, 600000)
    if err is not None:
        return "ERR " + err
    layers, err = int_in_range(lay_tok, 1, 64)
    if err is not None:
        return "ERR " + err
    complexity, err = int_in_range(cmp_tok, 0, 10000)
    if err is not None:
        return "ERR " + err
    tags = split_tags(tags_tok)
    if tags is None:
        return "ERR BAD_TAGS"
    hist.record(store)
    scene = Scene(sid, domain, title, duration, layers, complexity, tags)
    store.put(scene)
    return "OK ADD %s %d" % (sid, scene.revision)


def update_scene(store, hist, args):
    if len(args) != 3:
        return "ERR BAD_ARGS"
    sid, field, value = args
    if not is_valid_id(sid):
        return "ERR BAD_ID"
    scene = store.get(sid)
    if scene is None:
        return "ERR NO_ID"
    if field not in UPD_FIELDS:
        return "ERR BAD_FIELD"
    if field == "duration":
        parsed = int_in_range(value, 100, 600000)
    elif field == "layers":
        parsed = int_in_range(value, 1, 64)
    elif field == "complexity":
        parsed = int_in_range(value, 0, 10000)
    else:
        parsed = (None, None)
    if field in ("duration", "layers", "complexity"):
        num, err = parsed
        if err is not None:
            return "ERR " + err
    if field == "domain":
        domain = normalize_domain(value)
        if domain is None:
            return "ERR BAD_DOMAIN"
    elif field == "title":
        if not is_word(value, TITLE_MAX_LEN):
            return "ERR BAD_TITLE"
    elif field == "tags":
        tags = split_tags(value)
        if tags is None:
            return "ERR BAD_TAGS"
    hist.record(store)
    if field == "duration" or field == "layers" or field == "complexity":
        if field == "duration":
            scene.duration = num
        elif field == "layers":
            scene.layers = num
        else:
            scene.complexity = num
    elif field == "domain":
        scene.domain = domain
    elif field == "title":
        scene.title = value
    else:
        scene.tags = tags
    scene.revision += 1
    return "OK UPD %s %d" % (sid, scene.revision)


def delete_scene(store, hist, args):
    if len(args) != 1:
        return "ERR BAD_ARGS"
    sid = args[0]
    if not is_valid_id(sid):
        return "ERR BAD_ID"
    if not store.has(sid):
        return "ERR NO_ID"
    hist.record(store)
    store.remove(sid)
    return "OK DEL %s" % sid


def link_scenes(store, hist, args):
    if len(args) != 3:
        return "ERR BAD_ARGS"
    a, b, weight_tok = args
    if not is_valid_id(a) or not is_valid_id(b):
        return "ERR BAD_ID"
    if not store.has(a) or not store.has(b):
        return "ERR NO_ID"
    if a == b:
        return "ERR BAD_LINK"
    weight, err = int_in_range(weight_tok, 1, 1000)
    if err is not None:
        return "ERR " + err
    key = store.edge_key(a, b)
    if store.edges.get(key) == weight:
        return "ERR BAD_LINK"
    hist.record(store)
    store.set_edge(a, b, weight)
    return "OK LINK %s %s %d" % (a, b, weight)
