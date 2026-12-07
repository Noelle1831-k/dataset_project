"""Predicate filtering, ranking and deterministic top-K selection."""

from domain import CARS


def filter_racers(repository, status=None, car=None, min_net=None):
    """Return racers matching all supplied predicates, sorted by ID."""
    matches = []
    for racer in repository.all():
        if status is not None and racer.status != status:
            continue
        if car is not None and racer.car != car:
            continue
        if min_net is not None and racer.net() < min_net:
            continue
        matches.append(racer)
    return matches


def leader_rows(repository, metric="net", limit=5):
    """Select top-K rows with an explicit deterministic tie-break."""
    if metric == "best":
        rows = [racer for racer in repository.all() if racer.runs > 0]
    else:
        rows = repository.all()
    if metric == "net":
        rows.sort(key=lambda racer: (-racer.net(), racer.racer_id))
        value_of = lambda racer: racer.net()
    elif metric == "runs":
        rows.sort(key=lambda racer: (-racer.runs, racer.racer_id))
        value_of = lambda racer: racer.runs
    else:
        rows.sort(key=lambda racer: (racer.best_ms, racer.racer_id))
        value_of = lambda racer: racer.best_ms
    return [(racer, value_of(racer)) for racer in rows[:limit]]


def car_of_the_field(repository):
    """Return the most common car, using lexical order to settle ties."""
    counts = {car: 0 for car in CARS}
    for racer in repository.all():
        counts[racer.car] += 1
    if repository.size() == 0:
        return "NONE"
    return sorted(CARS, key=lambda car: (-counts[car], car))[0]
