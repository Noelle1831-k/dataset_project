"""Filtering, payload scanning and rule listing queries."""

from parser import parse_payload


def format_rule(rule):
    return "%d:%s:%d:%d:%d:%d" % (
        rule.rid,
        rule.name,
        rule.sev,
        rule.cat,
        rule.hits,
        rule.en,
    )


def list_rules(store):
    rows = store.ordered()
    parts = ["LIST", str(len(rows))]
    for rule in rows:
        parts.append(format_rule(rule))
    return " ".join(parts)


def match_rules(store, cat, hits):
    matched = []
    for rule in store.ordered():
        if not rule.en:
            continue
        if rule.cat != cat:
            continue
        if hits < rule.hits:
            continue
        matched.append(rule)
    return matched


def scan(store, payload_text):
    parsed = parse_payload(payload_text.strip())
    if parsed is None:
        return "ERR BAD_PAYLOAD"
    seen = set()
    ids = []
    for cat, hits in parsed:
        for rule in match_rules(store, cat, hits):
            if rule.rid in seen:
                continue
            seen.add(rule.rid)
            ids.append(rule.rid)
    score = 0
    for rid in ids:
        score += store.get(rid).weight()
    if score > 10000:
        score = 10000
    return "SCAN %d %d" % (len(ids), score)


def find_by_name(store, needle):
    hits = []
    for rule in store.ordered():
        if needle in rule.name:
            hits.append(rule.rid)
    return hits
