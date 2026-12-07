"""Filtering and range scans over the scene catalog."""

from parser import normalize_domain, parse_int, is_word


def scene_matches(scene, domain, low, high, tag):
    if domain is not None and scene.domain != domain:
        return False
    if scene.duration < low or scene.duration > high:
        return False
    if tag is not None and tag not in scene.tags:
        return False
    return True


def query_scenes(store, args):
    if len(args) != 4:
        return "ERR BAD_ARGS"
    domain_tok, low_tok, high_tok, tag_tok = args
    if domain_tok == "*":
        domain = None
    else:
        domain = normalize_domain(domain_tok)
        if domain is None:
            return "ERR BAD_DOMAIN"
    low = parse_int(low_tok)
    if low is None:
        return "ERR BAD_NUM"
    high = parse_int(high_tok)
    if high is None:
        return "ERR BAD_NUM"
    if low > high:
        return "ERR BAD_RANGE"
    if tag_tok == "-":
        tag = None
    elif is_word(tag_tok, 24):
        tag = tag_tok
    else:
        return "ERR BAD_TAGS"
    hits = []
    for sid in store.ids():
        scene = store.get(sid)
        if scene_matches(scene, domain, low, high, tag):
            hits.append(sid)
    if len(hits) == 0:
        return "OK QUERY 0"
    return "OK QUERY %d %s" % (len(hits), " ".join(hits))
