"""Predicate filtering, duplicate grouping, and deterministic top-K ordering."""

import domain
import lexer


def prepare_filter(fields):
    """Validate FILTER fields and return normalized criteria."""
    lexer.require_only(fields, {"min_size", "max_size", "name", "prefix", "hash", "limit"})
    low = lexer.parse_uint(fields["min_size"], 0, domain.MAX_SIZE) if "min_size" in fields else 0
    high = lexer.parse_uint(fields["max_size"], 0, domain.MAX_SIZE) if "max_size" in fields else domain.MAX_SIZE
    if low > high:
        raise lexer.TokenError(domain.ST_RANGE)
    name = lexer.valid_name(fields["name"]) if "name" in fields else None
    prefix = None
    if "prefix" in fields:
        prefix = lexer.check_text(fields["prefix"], lexer.NAME_CHARS, 1, 16)
    digest = lexer.valid_hash(fields["hash"]) if "hash" in fields else None
    limit = lexer.parse_uint(fields["limit"], 1, domain.MAX_LIMIT) if "limit" in fields else domain.DEFAULT_LIMIT
    return {"min": low, "max": high, "name": name, "prefix": prefix, "hash": digest, "limit": limit}


def filter_records(records, criteria):
    """Apply inclusive range and exact/prefix predicates."""
    matched = []
    for record in records:
        if record.size < criteria["min"] or record.size > criteria["max"]:
            continue
        if criteria["name"] is not None and record.name != criteria["name"]:
            continue
        if criteria["prefix"] is not None and not record.name.startswith(criteria["prefix"]):
            continue
        if criteria["hash"] is not None and record.hash != criteria["hash"]:
            continue
        matched.append(record)
    matched.sort(key=lambda rec: (-rec.size, rec.name, rec.id))
    return matched


def build_groups(records):
    """Group records by size and digest, retaining groups of two or more."""
    buckets = {}
    for record in records:
        buckets.setdefault(record.key(), []).append(record)
    groups = []
    for key, members in buckets.items():
        if len(members) < 2:
            continue
        size, digest = key
        reclaim = size * (len(members) - 1)
        ordered = domain.sort_key_files(members)
        groups.append({
            "size": size, "hash": digest, "count": len(members),
            "reclaim": reclaim, "keep": ordered[0].id, "files": ordered,
        })
    groups.sort(key=lambda item: (-item["reclaim"], -item["size"], item["hash"]))
    return groups


def totals(groups):
    """Aggregate duplicate counts and reclaimable bytes."""
    duplicates = 0
    reclaim = 0
    for group in groups:
        duplicates += group["count"] - 1
        reclaim += group["reclaim"]
    return duplicates, reclaim


def top_groups(groups, top):
    """Return the requested leaderboard prefix."""
    return groups[:top]
