from domain import SEVERITIES, WEIGHTS
from lexer import LANGS, RULE_RE, only_keys, optional, parse_int


def _prepare(registry, args):
    only_keys(args, {"file", "lang", "severity", "rule", "minline", "maxline", "sort", "limit"})
    file_id = optional(args, "file")
    if file_id is not None:
        registry.get_file(file_id)
    lang = optional(args, "lang")
    if lang is not None and lang not in LANGS:
        raise ValueError("ARG")
    severity = optional(args, "severity")
    if severity is not None and severity not in SEVERITIES:
        raise ValueError("ARG")
    rule = optional(args, "rule")
    if rule is not None and not RULE_RE.match(rule):
        raise ValueError("ARG")
    low = parse_int(optional(args, "minline", "0"), 0, 1000000)
    high = parse_int(optional(args, "maxline", "1000000"), 0, 1000000)
    if low > high:
        raise ValueError("RANGE")
    sort = optional(args, "sort", "id")
    if sort not in ("id", "risk", "line"):
        raise ValueError("ARG")
    limit = parse_int(optional(args, "limit", "500"), 1, 500)
    return file_id, lang, severity, rule, low, high, sort, limit


def filter_issues(registry, args):
    file_id, lang, severity, rule, low, high, sort, limit = _prepare(registry, args)
    found = []
    for record in registry.issues.values():
        source = registry.files[record.file_id]
        if file_id is not None and record.file_id != file_id:
            continue
        if lang is not None and source.lang != lang:
            continue
        if severity is not None and record.severity != severity:
            continue
        if rule is not None and record.rule != rule:
            continue
        if record.line < low or record.line > high:
            continue
        found.append(record)
    if sort == "risk":
        found.sort(key=lambda item: (-WEIGHTS[item.severity], item.issue_id))
    elif sort == "line":
        found.sort(key=lambda item: (item.line, item.file_id, item.issue_id))
    else:
        found.sort(key=lambda item: item.issue_id)
    return found[:limit]


def rank_files(registry, top):
    rows = []
    for source in registry.files.values():
        open_count = 0
        risk = 0
        for record in registry.issues.values():
            if record.file_id == source.file_id:
                open_count += 1
                risk += WEIGHTS[record.severity]
        if open_count:
            rows.append((risk, open_count, source.file_id))
    rows.sort(key=lambda row: (-row[0], -row[1], row[2]))
    return rows[:top]
