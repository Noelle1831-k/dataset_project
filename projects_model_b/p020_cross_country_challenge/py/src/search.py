"""Predicate filtering, range scans and multi-key top-K leaderboards."""

from domain import STAGES


def _time_key(record):
    """Primary ordering key: fastest time first, then insertion order."""
    return (record["time"], record["seq"], record["vid"])


def leaderboard(results, stage, top_k):
    """Best `top_k` runs for one stage ordered by time, seq, then vehicle id."""
    pool = [record for record in results if record["stage"] == stage]
    pool.sort(key=_time_key)
    return pool[:top_k]


def filter_results(results, vehicles, cls, max_time):
    """Range scan over results honouring an optional class predicate."""
    hits = []
    for record in results:
        if record["time"] > max_time:
            continue
        if cls != "all":
            vehicle = vehicles.get(record["vid"])
            if vehicle is None or vehicle.cls != cls:
                continue
        hits.append(record)
    hits.sort(key=lambda r: (r["time"], r["vid"], r["stage"], r["seq"]))
    return hits


def best_by_stage(results):
    """Pick the winning run per stage in canonical stage order."""
    winners = []
    for stage in STAGES:
        pool = [record for record in results if record["stage"] == stage]
        if not pool:
            continue
        pool.sort(key=_time_key)
        winners.append(pool[0])
    return winners


def scan_rig(results, vid):
    """All runs for a single rig sorted fastest first."""
    pool = [record for record in results if record["vid"] == vid]
    pool.sort(key=_time_key)
    return pool
