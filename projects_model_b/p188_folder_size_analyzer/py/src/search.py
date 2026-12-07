"""Predicate filtering, deterministic ordering, and top-K selection."""
from lexer import ERR_BAD_ARG, MAX_SIZE, decode_int, require_keys, valid_id
from domain import ROOT


def sort_key(folder):
    """Canonical ordering: size desc, files desc, id asc."""
    return (-folder.size, -folder.files, folder.fid)


def collect_filter(registry, args):
    """Resolve FILTER arguments into an ordered folder list."""
    err = require_keys(args, (), ("parent", "min", "max"))
    if err:
        return None, err
    parent = args.get("parent")
    lo = decode_int(args.get("min", "0"), MAX_SIZE)
    hi = decode_int(args.get("max", str(MAX_SIZE)), MAX_SIZE)
    if lo is None or hi is None or lo > hi:
        return None, ERR_BAD_ARG
    if parent is not None and parent != ROOT and not valid_id(parent):
        return None, ERR_BAD_ARG
    pool = registry.entries(parent)
    rows = [f for f in pool if lo <= f.size <= hi]
    rows.sort(key=sort_key)
    return rows, None


def collect_leaderboard(registry, args):
    """Resolve LEADERBOARD k (default 10, allowed 1..256) into ranked rows."""
    err = require_keys(args, (), ("k",))
    if err:
        return None, err
    limit = decode_int(args.get("k", "10"), 256)
    if limit is None or limit < 1:
        return None, ERR_BAD_ARG
    rows = sorted(registry.entries(), key=sort_key)[:limit]
    total = registry.total_bytes()
    ranked = []
    for index, folder in enumerate(rows, start=1):
        share = 0 if total == 0 else (folder.size * 10000) // total
        ranked.append((index, folder, share))
    return (ranked, limit), None
