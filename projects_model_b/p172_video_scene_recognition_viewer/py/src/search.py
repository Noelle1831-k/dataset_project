"""Predicate filtering, ordering, and top-K scene selection."""


def matches(scene, min_score, max_score, label):
    """Apply score and label predicates without side effects."""
    if scene.score < min_score or scene.score > max_score:
        return False
    if label is not None and scene.label != label:
        return False
    return True


def sort_key(scene, mode):
    """Build a stable multi-key tuple for one sort mode."""
    if mode == "score":
        return (scene.score, scene.start, scene.ident)
    if mode == "id":
        return (scene.ident, scene.start, scene.score)
    return (scene.start, scene.score, scene.ident)


def filter_scenes(scenes, min_score, max_score, label, mode, order):
    """Return matching scenes in deterministic multi-key order."""
    selected = []
    for scene in scenes:
        if matches(scene, min_score, max_score, label):
            selected.append(scene)
    reverse = order == "desc"
    selected.sort(key=lambda item: sort_key(item, mode), reverse=reverse)
    return selected


def leaderboard(scenes, limit):
    """Select the highest scoring scenes with stable tie-breakers."""
    ordered = sorted(scenes, key=lambda item: (-item.score, item.start, item.ident))
    return ordered[:limit]
