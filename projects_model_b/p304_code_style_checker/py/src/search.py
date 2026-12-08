"""Predicate filtering, deterministic sorting, and top-K rankings."""

import domain
import lexer

FILTER_KEYS = {"id", "path", "lang", "grade", "status", "min_score", "max_score", "sort", "order", "limit"}
SORT_KEYS = {"id", "path", "lang", "score", "lines", "grade"}
GRADES = {"A", "B", "C", "D", "F", "-"}
ORDERS = {"ASC", "DESC"}


def _field(record, key):
    """Read a sortable record field by its public query name."""
    names = {"id": "file_id", "path": "path", "lang": "lang", "score": "score", "lines": "lines", "grade": "grade"}
    return getattr(record, names[key])


def _parse_filter(tokens):
    """Validate filter controls and return a normalized criteria dictionary."""
    pairs, error = lexer.parse_pairs(tokens)
    if error:
        return None, error
    for key in pairs:
        if key not in FILTER_KEYS:
            return None, "BAD_KEY"
    spec = {"sort": "id", "order": "ASC", "limit": 1000}
    for key, value in pairs.items():
        if key == "id":
            decoded, error = lexer.decode_id(value)
            if error:
                return None, error
            spec[key] = decoded
        elif key == "path":
            decoded, error = lexer.decode_path(value)
            if error:
                return None, error
            spec[key] = decoded
        elif key == "lang":
            decoded, error = lexer.decode_lang(value)
            if error:
                return None, error
            spec[key] = decoded
        elif key in ("grade", "status", "sort", "order"):
            normalized = value.lower() if key == "sort" else value.upper()
            allowed = {"grade": GRADES, "status": set(domain.STATUSES), "sort": SORT_KEYS, "order": ORDERS}[key]
            if normalized not in allowed:
                return None, "BAD_KEY"
            spec[key] = normalized
        elif key == "limit":
            decoded, error = lexer.decode_int(value, 1, 1000)
            if error:
                return None, error
            spec[key] = decoded
        else:
            low = -1 if key == "min_score" else 0
            decoded, error = lexer.decode_int(value, low, 10000)
            if error:
                return None, error
            spec[key] = decoded
    if spec.get("min_score", -1) > spec.get("max_score", 10000):
        return None, "BAD_RANGE"
    return spec, None


def handle_filter(registry, tokens):
    """Render matching records with count header and canonical rows."""
    spec, error = _parse_filter(tokens[1:])
    if error:
        return ["ERR " + error]
    rows = []
    for record in registry.records():
        if "id" in spec and record.file_id != spec["id"]:
            continue
        if "path" in spec and record.path != spec["path"]:
            continue
        if "lang" in spec and record.lang != spec["lang"]:
            continue
        if "grade" in spec and record.grade != spec["grade"]:
            continue
        if "status" in spec and record.status != spec["status"]:
            continue
        if record.score < spec.get("min_score", -1) or record.score > spec.get("max_score", 10000):
            continue
        rows.append(record)
    sort_key = spec["sort"]
    rows.sort(key=lambda record: (record.path, record.file_id))
    rows.sort(key=lambda record: _field(record, sort_key), reverse=spec["order"] == "DESC")
    rows = rows[: spec["limit"]]
    lines = [f"OK FILTER count={len(rows)}"]
    for record in rows:
        lines.append(
            f"ROW id={record.file_id} path={record.path} lang={record.lang} lines={record.lines} "
            f"score={record.score} grade={record.grade} status={record.status} audits={record.audits}"
        )
    return lines


def handle_leaderboard(registry, tokens):
    """Rank audited files by score with path and ID tie-breakers."""
    limit, lang = 5, None
    seen_limit = False
    for token in tokens[1:]:
        if "=" in token:
            pairs, error = lexer.parse_pairs([token])
            if error or "lang" not in pairs:
                return ["ERR BAD_KEY"]
            if lang is not None:
                return ["ERR SYNTAX"]
            lang, error = lexer.decode_lang(pairs["lang"])
            if error:
                return ["ERR " + error]
        else:
            if seen_limit:
                return ["ERR SYNTAX"]
            limit, error = lexer.decode_int(token, 1, 50)
            if error:
                return ["ERR " + error]
            seen_limit = True
    rows = registry.audited()
    if lang is not None:
        rows = [record for record in rows if record.lang == lang]
    rows.sort(key=lambda record: (record.path, record.file_id))
    rows.sort(key=lambda record: record.score, reverse=True)
    rows = rows[:limit]
    lines = [f"OK LEADERBOARD count={len(rows)}"]
    for position, record in enumerate(rows, 1):
        lines.append(
            f"RANK pos={position} id={record.file_id} score={record.score} path={record.path} grade={record.grade}"
        )
    return lines
