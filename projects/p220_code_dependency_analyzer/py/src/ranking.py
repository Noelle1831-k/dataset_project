"""Impact scoring and deterministic multi-key top-K ordering."""

from query import reverse_reach, ids_of_kind


def impact_scores(store, kind):
    if kind is None:
        ids = store.all_ids()
    else:
        ids = ids_of_kind(store, kind)
    scores = []
    for nid in ids:
        reachable = reverse_reach(store, nid)
        scores.append((nid, len(reachable)))
    return scores


def rank(store, k, kind):
    scores = impact_scores(store, kind)
    scores.sort(key=lambda pair: (-pair[1], pair[0]))
    selected = []
    index = 0
    while index < len(scores) and index < k:
        selected.append(scores[index])
        index += 1
    return selected


