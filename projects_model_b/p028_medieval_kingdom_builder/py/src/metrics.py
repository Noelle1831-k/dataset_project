"""Statistical rollups and canonical single-line output formatters."""

from domain import kind_name


def format_state(realm):
    """Canonical state suffix shared by every mutating command record."""
    return (
        "turn=%d gold=%d food=%d wood=%d stone=%d pop=%d army=%d defense=%d structures=%d score=%d"
        % (
            realm.turn,
            realm.gold,
            realm.food,
            realm.wood,
            realm.stone,
            realm.pop,
            realm.army,
            realm.defense(),
            len(realm.structures),
            realm.score(),
        )
    )


def summarize(items):
    """Roll up count, total, mean level (x10), median and max scores."""
    count = len(items)
    if count == 0:
        return {
            "matched": 0,
            "total_score": 0,
            "mean_level_x10": 0,
            "median_score": 0,
            "max_score": 0,
        }
    scores = sorted(item.score() for item in items)
    level_total = sum(item.level for item in items)
    middle = count // 2
    if count % 2 == 1:
        median = scores[middle]
    else:
        median = (scores[middle - 1] + scores[middle]) // 2
    top = scores[-1]
    return {
        "matched": count,
        "total_score": sum(scores),
        "mean_level_x10": level_total * 10 // count,
        "median_score": median,
        "max_score": top,
    }


def format_header(summary, shown):
    """Header record for a REPORT response."""
    return (
        "REPORT ok=1 matched=%d shown=%d total_score=%d mean_level_x10=%d median_score=%d max_score=%d"
        % (
            summary["matched"],
            shown,
            summary["total_score"],
            summary["mean_level_x10"],
            summary["median_score"],
            summary["max_score"],
        )
    )


def format_row(item):
    """One structure row record."""
    return "ROW id=%d type=%s level=%d score=%d" % (
        item.sid,
        kind_name(item.kind),
        item.level,
        item.score(),
    )
