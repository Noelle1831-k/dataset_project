"""Aggregate statistics and multi-line report formatting."""

from query import find_top, type_report_lines
from ranking import kingdom_score, score_building


def mean_level(kingdom):
    count = len(kingdom.buildings)
    if count == 0:
        return 0
    return kingdom.level_total() // count


def stats_lines(kingdom):
    score = kingdom_score(kingdom, score_building)
    total_levels = kingdom.level_total()
    average = mean_level(kingdom)
    top = find_top(kingdom.buildings, score_building)
    label = top.name if top is not None else "-"
    lines = []
    lines.append(
        f"STATS tick={kingdom.tick} buildings={len(kingdom.buildings)} score={score}"
    )
    lines.append(
        f"RES gold={kingdom.gold} food={kingdom.food} stone={kingdom.stone} "
        f"prestige={kingdom.prestige} defense={kingdom.defense} army={kingdom.army}"
    )
    lines.append(f"AGG levels={total_levels} mean_level={average} top={label}")
    lines.extend(type_report_lines(kingdom))
    lines.append("END")
    return lines
