"""Deterministic multi-key level ranking."""


def status_label(level):
    return "SOLVED" if level.status == "SOLVED" else "PLAYING"


def rank_key(level):
    solved_rank = 0 if level.status == "SOLVED" else 1
    return (solved_rank, -level.score, level.moves, level.id)


def ordered_levels(store_obj):
    return sorted(store_obj.levels, key=rank_key)


def rank_lines(store_obj, top_k):
    if top_k <= 0:
        return []
    lines = []
    ordered = ordered_levels(store_obj)
    count = min(top_k, len(ordered))
    for index in range(count):
        level = ordered[index]
        lines.append(
            "RANK %d %s %s %d %d"
            % (index + 1, level.id, status_label(level), level.score, level.moves)
        )
    return lines
