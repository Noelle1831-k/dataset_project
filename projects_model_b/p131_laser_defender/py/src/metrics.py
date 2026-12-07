"""Statistical rollups and canonical report formatting."""

from search import is_fragile, median, top_threat


def _accuracy(state):
    return (state.hits * 10000) // state.shots if state.shots else 0


def format_state(state):
    return ("STATE sector=%s difficulty=%d tick=%d hull=%d barrier=%d charges=%d "
            "laser=%d shield=%d score=%d enemies=%d game=%s" %
            (state.sector, state.difficulty, state.tick, state.hull, state.barrier,
             state.charges, state.laser, state.shield_level, state.score,
             len(state.enemies), "DOWN" if state.game_over else "ACTIVE"))


def format_score(state):
    return ("SCORE points=%d kills=%d breaches=%d shots=%d hits=%d accuracy_bp=%d" %
            (state.score, state.kills, state.breaches, state.shots, state.hits, _accuracy(state)))


def format_stats(state):
    values = [item.hp for item in state.enemies]
    leader = top_threat(state, 1)
    top = leader[0] if leader else None
    return ("STATS enemies=%d avg_hp=%d median_hp=%d min_hp=%d max_hp=%d pressure=%d "
            "fragile=%d accuracy_bp=%d top=%s top_speed=%d" %
            (len(values), sum(values) // len(values) if values else 0, median(values),
             min(values) if values else 0, max(values) if values else 0,
             sum(item.speed for item in state.enemies),
             sum(1 for item in state.enemies if is_fragile(item)), _accuracy(state),
             top.ident if top else "-", top.speed if top else 0))


def format_lanes(rows):
    return ["LANE lane=%d enemies=%d nearest=%d pressure=%d" % row for row in rows]
