"""Deterministic multi-key ranking of cascade records."""


def record_key(record):
    return (
        -record["gain"],
        -record["combo"],
        -record["cleared"],
        record["move"],
    )


def top_records(game, limit):
    ordered = sorted(game.cascades, key=record_key)
    return ordered[:limit]


def format_rank(records):
    if not records:
        return "RANK 0"
    parts = []
    for record in records:
        parts.append("{}:{}:{}:{}".format(
            record["move"],
            record["combo"],
            record["cleared"],
            record["gain"],
        ))
    return "RANK {} {}".format(len(records), " ".join(parts))


def rank_query(game, limit):
    selected = top_records(game, limit)
    return format_rank(selected)
