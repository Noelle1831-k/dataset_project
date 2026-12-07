"""Score-filtered listing and stable identifier ordering."""

from ranking import score_of


def list_clips(store, min_score):
    matches = []
    for item in store.items.values():
        score = score_of(item)
        if score >= min_score:
            matches.append(item)
    matches.sort(key=lambda item: item["id"])
    return matches


def clip_row(item):
    return "{} {} {} {} {} {} {} {}".format(
        item["id"],
        item["duration_ms"],
        item["quality"],
        item["cuts"],
        item["cut_ms"],
        item["transition_ms"],
        item["boost"],
        score_of(item),
    )


def format_listing(matches):
    lines = ["LIST {}".format(len(matches))]
    for item in matches:
        lines.append(clip_row(item))
    return lines
