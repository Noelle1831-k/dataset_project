"""Integer aggregate statistics and quest report formatting."""
from lexer import LexError, parse_id, require_keys


def summarize(scores):
    """Return count, floor mean, median, p90, min, and max for scores."""
    ordered = sorted(scores, key=int)
    count = len(ordered)
    if count == 0:
        return {"count": 0, "mean": 0, "median": 0, "p90": 0, "min": 0, "max": 0}
    total = 0
    for value in ordered:
        total += value
    middle = count // 2
    if count % 2 == 1:
        median = ordered[middle]
    else:
        median = (ordered[middle - 1] + ordered[middle]) // 2
    rank = (90 * count + 99) // 100
    p90 = ordered[rank - 1]
    return {
        "count": count,
        "mean": total // count,
        "median": median,
        "p90": p90,
        "min": ordered[0],
        "max": ordered[-1],
    }


def render_report(repository, fields):
    """Render either one quest report or a repository-wide summary."""
    require_keys(fields, ("id",))
    if "id" in fields:
        qid = parse_id(fields["id"])
        quest = repository.get(qid)
        if quest is None:
            raise LexError("NOT_FOUND")
        return [
            f"OK REPORT id={qid} score={quest.score} grade={quest.grade} "
            f"power={quest.power} skill={quest.skill} time={quest.time} "
            f"tier={quest.tier}"
        ]
    scores = [quest.score for quest in repository.all()]
    stats = summarize(scores)
    return [
        f"OK REPORT count={stats['count']} mean={stats['mean']} "
        f"median={stats['median']} p90={stats['p90']} "
        f"min={stats['min']} max={stats['max']}"
    ]
