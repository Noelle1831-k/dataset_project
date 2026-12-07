"""Filtering, range scans and predicate matching over the live timeline."""

from parser import parse_uint, parse_tier, parse_trans, is_ident, err


def match_clip(clip, kind, arg):
    if kind == "tier":
        return clip["tier"] == arg
    if kind == "mindur":
        return clip["dur"] >= arg
    if kind == "maxdur":
        return clip["dur"] <= arg
    if kind == "trans":
        return clip["trans"] == arg
    if kind == "src":
        return clip["src"] == arg
    return False


def parse_filter(kind, raw):
    if kind == "tier":
        return parse_tier(raw)
    if kind == "trans":
        return parse_trans(raw)
    if kind == "mindur" or kind == "maxdur":
        return parse_uint(raw, 0, 600000)
    if kind == "src":
        return raw if is_ident(raw) else None
    return None


def scan(store, kind, arg):
    hits = []
    for clip in store.ordered():
        if match_clip(clip, kind, arg):
            hits.append(clip)
    return hits


def summarize(hits):
    total = 0
    for clip in hits:
        total += clip["dur"]
    first = hits[0]["id"] if hits else "-"
    return (len(hits), total, first)


def cmd_query(store, args):
    if len(args) != 2:
        return err("ARGS")
    kind = args[0]
    if kind not in ("tier", "mindur", "maxdur", "trans", "src"):
        return err("DOMAIN")
    arg = parse_filter(kind, args[1])
    if arg is None:
        return err("NUM")
    hits = scan(store, kind, arg)
    count, total, first = summarize(hits)
    return "OK %d %d %s" % (count, total, first)


def slice_list(store, start, count):
    clips = store.ordered()
    if start > len(clips):
        return None
    if count < 0:
        end = len(clips)
    else:
        end = start + count
        if end > len(clips):
            end = len(clips)
    return clips[start:end]


def cmd_list(store, start, count):
    part = slice_list(store, start, count)
    if part is None:
        return err("DOMAIN")
    if not part:
        return "OK 0 -"
    tokens = []
    for clip in part:
        tokens.append("%s:%d" % (clip["id"], clip["dur"]))
    return "OK %d " % len(part) + " ".join(tokens)
