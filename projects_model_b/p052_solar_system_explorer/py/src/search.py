"""Predicate filters and deterministic multi-key leaderboard sorting."""


def filter_missions(missions, body=None):
    """Keep missions docked at an optional canonical body."""
    if body is None:
        return list(missions)
    return [mission for mission in missions if mission.at == body]


def _primary(mission, sort_key):
    if sort_key == "FUEL":
        return mission.fuel
    if sort_key == "HULL":
        return mission.hull
    return mission.science


def rank_missions(missions, sort_key, descending, top):
    """Sort by the requested key with mission ID as the ascending tie-break."""
    if sort_key == "ID":
        ordered = sorted(missions, key=lambda mission: mission.mid, reverse=descending)
    else:
        if descending:
            ordered = sorted(missions, key=lambda mission: (-_primary(mission, sort_key), mission.mid))
        else:
            ordered = sorted(missions, key=lambda mission: (_primary(mission, sort_key), mission.mid))
    return ordered[:top]
