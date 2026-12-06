"""Filtering, lookup, report formatting and ranking queries."""

import analytics
import ranking
import store


def ordered_structures(state):
    return sorted(state.structures, key=lambda item: item["id"])


def list_by_type(state, type_id):
    return [item for item in ordered_structures(state)
            if item["type"] == type_id]


def lookup(state, structure_id):
    return store.find_structure(state, structure_id)


def format_structure(item):
    return ("S id=%d type=%s level=%d score=%d"
            % (item["id"], store.type_name(item["type"]),
               item["level"], ranking.structure_score(item)))


def list_lines(state, type_id=None):
    items = ordered_structures(state)
    if type_id is not None:
        items = [item for item in items if item["type"] == type_id]
    lines = [format_structure(item) for item in items]
    lines.append("END count=%d" % len(items))
    return lines


def top_lines(state, limit):
    items = ranking.rank_structures(state)
    lines = []
    for position, item in enumerate(items[:limit], start=1):
        lines.append("R rank=%d id=%d type=%s level=%d score=%d"
                     % (position, item["id"], store.type_name(item["type"]),
                        item["level"], ranking.structure_score(item)))
    lines.append("END count=%d" % min(limit, len(items)))
    return lines


def state_line(state):
    return ("STATE planet=%s tick=%d pop=%d cap=%d metal=%d energy=%d "
            "food=%d science=%d alerts=%d"
            % (state.planet, state.tick, state.pop,
               store.total_capacity(state), state.metal, state.energy,
               state.food, state.science, state.alerts))


def stats_line(state):
    summary = analytics.compute_stats(state)
    return ("STATS structures=%d levels=%d cap=%d mean=%d median=%d "
            "top=%s score=%d alerts=%d"
            % (summary["count"], summary["levels"], summary["capacity"],
               summary["mean"], summary["median"], summary["dominant"],
               summary["score"], state.alerts))
