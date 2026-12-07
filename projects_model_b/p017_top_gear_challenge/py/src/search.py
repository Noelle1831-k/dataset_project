"""Predicate filtering, multi-key ordering and top-K leaderboard output."""

from lexer import SyntaxFault, reject_unknown, decode_int, decode_choice
import metrics

SORT_KEYS = ("score", "time", "dist")


def eligible(cars):
    """Keep only machines that actually completed at least one move."""
    kept = []
    for car in cars:
        if car.moves > 0:
            kept.append(car)
    return kept


def order_cars(cars, session, sort_key):
    """Total ordering with an explicit id tie-break so no sort stability is needed."""
    if sort_key == "time":
        return sorted(cars, key=lambda car: (car.ticks, -car.dist, car.cid))
    if sort_key == "dist":
        return sorted(cars, key=lambda car: (-car.dist,
                                             -metrics.score_of(car, session),
                                             car.cid))
    return sorted(cars, key=lambda car: (-metrics.score_of(car, session),
                                         car.ticks, car.cid))


def leaderboard_command(engine, fields):
    reject_unknown(fields, ("k", "sort"))
    top_k = decode_int(fields, "k", 1, 50, 10)
    sort_key = decode_choice(fields, "sort", SORT_KEYS, "score")
    if not engine.registry.has_session():
        raise SyntaxFault("STATE")
    pool = eligible(engine.registry.moved_cars())
    if not pool:
        raise SyntaxFault("EMPTY")
    session = engine.registry.session
    ordered = order_cars(pool, session, sort_key)
    shown = ordered[:top_k]
    scores = []
    for car in pool:
        scores.append(metrics.score_of(car, session))
    lines = ["OK LEADERBOARD count=%d shown=%d median=%d p90=%d sort=%s"
             % (len(pool), len(shown), metrics.median_int(scores),
                metrics.percentile_int(scores, 90), sort_key)]
    position = 1
    while position <= len(shown):
        car = shown[position - 1]
        lines.append(metrics.row_line(position, car, metrics.score_of(car, session)))
        position += 1
    return lines
