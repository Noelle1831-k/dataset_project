"""Deterministic multi-key ranking with primary score and id tie-break."""

from parser import normalize_domain, int_in_range

PRIMARY_FIELDS = ("complexity", "duration", "layers", "degree")


def score_of(store, scene, primary):
    if primary == "degree":
        return store.degree(scene.sid)
    if primary == "duration":
        return scene.duration
    if primary == "layers":
        return scene.layers
    return scene.complexity


def rank_scenes(store, args):
    if len(args) != 3:
        return "ERR BAD_ARGS"
    domain_tok, count_tok, primary = args
    if domain_tok == "*":
        domain = None
    else:
        domain = normalize_domain(domain_tok)
        if domain is None:
            return "ERR BAD_DOMAIN"
    limit, err = int_in_range(count_tok, 1, 256)
    if err is not None:
        return "ERR " + err
    if primary not in PRIMARY_FIELDS:
        return "ERR BAD_FIELD"
    rows = []
    for sid in store.ids():
        scene = store.get(sid)
        if domain is not None and scene.domain != domain:
            continue
        rows.append((score_of(store, scene, primary), sid))
    rows.sort(key=lambda pair: (-pair[0], pair[1]))
    take = limit if limit < len(rows) else len(rows)
    parts = []
    for index in range(take):
        score, sid = rows[index]
        parts.append("%s:%d" % (sid, score))
    if take == 0:
        return "OK RANK 0"
    return "OK RANK %d %s" % (take, " ".join(parts))
