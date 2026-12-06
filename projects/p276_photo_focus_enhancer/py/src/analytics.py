"""Aggregate image statistics and formatted report generation."""

from ranking import focus_score


def image_statistics(image):
    count = len(image.pixels)
    total = sum(image.pixels)
    smallest = min(image.pixels)
    largest = max(image.pixels)
    mean_value = total // count
    focus = focus_score(image)
    return {
        "count": count,
        "min": smallest,
        "max": largest,
        "sum": total,
        "mean": mean_value,
        "focus": focus,
    }


def stats_line(image):
    values = image_statistics(image)
    return "STATS %s %d %d %d %d %d %d" % (
        image.ident,
        values["count"],
        values["min"],
        values["max"],
        values["sum"],
        values["mean"],
        values["focus"],
    )


def stats_command(store, ident):
    image = store.get(ident)
    if image is None:
        return "ERR NO_IMAGE"
    return stats_line(image)
