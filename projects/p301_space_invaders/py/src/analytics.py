"""Aggregate statistics and fixed-format report emission."""

import store


def mean_hp(w):
    """Floor integer mean hit points across active entities."""
    total = 0
    count = 0
    for ent in w.entities:
        if not ent.active:
            continue
        total += ent.hp
        count += 1
    if count == 0:
        return 0
    return total // count


def best_score(w):
    """Highest-score active entity with ascending-id tie-break."""
    best = None
    for ent in w.entities:
        if not ent.active:
            continue
        if best is None:
            best = ent
            continue
        if ent.score > best.score:
            best = ent
            continue
        if ent.score == best.score and ent.eid < best.eid:
            best = ent
    return best


def stats(w, hist):
    """Build the multi-line STATS report."""
    active = w.active_count()
    lines = []
    lines.append(
        "STATS tick=%d entities=%d active=%d projectiles=%d"
        % (w.tick, len(w.entities), active, len(w.shots))
    )
    lines.append("SCORE total=%d kills=%d losses=%d" % (w.score, w.kills, w.losses))
    lines.append(
        "KINDS player=%d alien=%d boss=%d powerup=%d"
        % (
            w.kind_count("player"),
            w.kind_count("alien"),
            w.kind_count("boss"),
            w.kind_count("powerup"),
        )
    )
    lines.append("MEAN hp=%d" % mean_hp(w))
    champ = best_score(w)
    if champ is None:
        lines.append("MAXSCORE id=- score=0")
    else:
        lines.append("MAXSCORE id=%s score=%d" % (champ.eid, champ.score))
    lines.append("UNDO depth=%d" % hist.depth())
    return lines


def state(w, hist):
    """Single-line compact world state snapshot."""
    if not w.inited:
        return ["ERR NOINIT"]
    return [
        "STATE %d %d %d %d %d %d %d %d"
        % (
            w.tick,
            len(w.entities),
            w.active_count(),
            len(w.shots),
            w.score,
            w.kills,
            w.losses,
            hist.depth(),
        )
    ]


def capacity(w):
    """Remaining entity headroom, used by the LIMIT guard."""
    return store.MAX_ENTITIES - len(w.entities)
