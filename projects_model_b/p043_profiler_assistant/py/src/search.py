"""Predicate scans, multi-key sorting, and top-K leaderboards."""


def _row(profile):
    return "ROW id=%s cpu=%d mem=%d io=%d calls=%d" % (
        profile.id, profile.cpu, profile.mem, profile.io, profile.calls)


def filter_records(repository, query):
    """Scan an inclusive metric range, sort deterministically, and limit."""
    field = query["field"]
    matches = [record for record in repository.values()
               if query["min"] <= record.metric(field) <= query["max"]]
    if query["sort"] == "id":
        matches.sort(key=lambda record: record.id)
    else:
        sort_field = query["sort"]
        matches.sort(key=lambda record: (record.metric(sort_field), record.id))
    total = len(matches)
    top = query["top"]
    if top > 0:
        matches = matches[:top]
    lines = ["OK FILTER count=%d shown=%d" % (total, len(matches))]
    lines.extend(_row(record) for record in matches)
    return lines


def leaderboard(repository, query):
    """Rank records by descending score with an ascending id tie-break."""
    metric = query["metric"]
    scored = [(record.metric(metric), record) for record in repository.values()]
    scored.sort(key=lambda pair: (-pair[0], pair[1].id))
    total = len(scored)
    shown = scored[:query["top"]]
    lines = ["OK LEADERBOARD count=%d shown=%d" % (total, len(shown))]
    for position, (score, record) in enumerate(shown, 1):
        lines.append("RANK %d id=%s score=%d" % (position, record.id, score))
    return lines
