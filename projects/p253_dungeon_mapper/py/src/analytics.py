"""Aggregate score and map-statistics reports."""
import query
import ranking
import store

KIND_KEYS = ("rooms", "corridors", "traps", "treasures")


def score_state(state):
    store.ensure_ready(state)
    tiles = query.filter_tiles(state, 0)
    tile_total = 0
    for unused_id, tile in tiles:
        tile_total += ranking.tile_points(tile)
    links = len(state["edges"])
    components, largest = query.component_stats(state)
    total = tile_total + 3 * links + 5 * largest
    return {
        "total": total,
        "tiles": len(tiles),
        "links": links,
        "components": components,
        "largest": largest,
    }


def score_report(state):
    score = score_state(state)
    return (
        "SCORE "
        + str(score["total"])
        + " tiles="
        + str(score["tiles"])
        + " links="
        + str(score["links"])
        + " components="
        + str(score["components"])
        + " largest="
        + str(score["largest"])
    )


def stats_state(state):
    store.ensure_ready(state)
    tiles = query.filter_tiles(state, 0)
    counts = [0, 0, 0, 0]
    value_total = 0
    value_max = 0
    for unused_id, tile in tiles:
        counts[tile["kind"] - 1] += 1
        value_total += tile["value"]
        if tile["value"] > value_max:
            value_max = tile["value"]
    count = len(tiles)
    mean = value_total // count if count > 0 else 0
    components, largest = query.component_stats(state)
    return {
        "count": count,
        "value": value_total,
        "mean": mean,
        "max": value_max,
        "counts": counts,
        "links": len(state["edges"]),
        "components": components,
        "largest": largest,
    }


def stats_report(state):
    stats = stats_state(state)
    counts = stats["counts"]
    return (
        "STATS tiles="
        + str(stats["count"])
        + " value="
        + str(stats["value"])
        + " mean="
        + str(stats["mean"])
        + " max="
        + str(stats["max"])
        + " rooms="
        + str(counts[0])
        + " corridors="
        + str(counts[1])
        + " traps="
        + str(counts[2])
        + " treasures="
        + str(counts[3])
        + " links="
        + str(stats["links"])
        + " components="
        + str(stats["components"])
        + " largest="
        + str(stats["largest"])
    )
