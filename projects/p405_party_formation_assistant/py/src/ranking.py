"""Deterministic multi-key ranking and greedy formation search."""

from analytics import evaluate_party

MAX_PASSES = 4


def top_k(roster, k):
    if k <= 0:
        return []
    ordered = sorted(
        roster,
        key=lambda ch: (-ch["power"], -ch["synergy"], ch["id"]),
    )
    if k > len(ordered):
        return ordered
    return ordered[:k]


def _score(roster, ids):
    return evaluate_party(roster, ids)[0]


def _greedy_picks(roster, maxsize):
    pool = sorted(roster, key=lambda ch: ch["id"])
    selected = []
    while len(selected) < maxsize:
        best = None
        best_key = None
        for ch in pool:
            if ch["id"] in selected:
                continue
            trial = selected + [ch["id"]]
            score = _score(roster, trial)
            key = (score, ch["power"], -ch["id"])
            if best_key is None or key > best_key:
                best_key = key
                best = ch
        if best is None:
            break
        selected.append(best["id"])
    return selected


def _improve(roster, selected, maxsize):
    pool = sorted(roster, key=lambda ch: ch["id"])
    passes = 0
    improved = True
    while improved and passes < MAX_PASSES:
        improved = False
        passes += 1
        for slot in sorted(selected):
            base_ids = [cid for cid in selected if cid != slot]
            best_id = None
            best_score = _score(roster, base_ids)
            for ch in pool:
                if ch["id"] in base_ids:
                    continue
                trial = base_ids + [ch["id"]]
                score = _score(roster, trial)
                if score > best_score:
                    best_score = score
                    best_id = ch["id"]
            if best_id is not None:
                selected = base_ids + [best_id]
                improved = True
    return selected


def build_party(roster, maxsize):
    if not roster or maxsize <= 0:
        return 0, []
    selected = _greedy_picks(roster, maxsize)
    selected = _improve(roster, selected, maxsize)
    selected.sort()
    return _score(roster, selected), selected
