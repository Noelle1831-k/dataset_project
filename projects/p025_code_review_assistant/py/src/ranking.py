"""Deterministic review score ranking."""

def rank_key(ent):
    """Sort tuple: score descending, then identifier ascending."""
    millis = ent.report.millis
    return (-millis, ent.id)


def ranked_entries(entries):
    ranked = sorted(entries.values(), key=rank_key)
    return ranked


def limited_rank(entries, wanted):
    ranked = ranked_entries(entries)
    limit = wanted if wanted < len(ranked) else len(ranked)
    return ranked[:limit]


def rank_lines(entries, wanted, fmt):
    chosen = limited_rank(entries, wanted)
    out = [f"TOP {len(chosen)}"]
    for pos, ent in enumerate(chosen):
        out.append(
            f"  #{pos + 1} id={ent.id} score={fmt(ent.report.millis)} "
            f"grade={ent.report.grade} rev={ent.rev}"
        )
    return out
