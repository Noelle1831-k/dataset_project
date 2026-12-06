import query
import ranking


def totals_for(colony, items):
    totals = {"alloys": 0, "energy": 0, "science": 0, "food": 0, "upkeep": 0}
    for item in items:
        output = ranking.structure_output(colony, item)
        if item.kind == "MINE":
            totals["alloys"] += output
        elif item.kind == "REACTOR":
            totals["energy"] += output
        elif item.kind == "LAB":
            totals["science"] += output
        elif item.kind == "FARM":
            totals["food"] += output
        totals["upkeep"] += item.level
    return totals


def render_report(colony, kind=None):
    selected = None if kind is None or kind == "ALL" else kind
    visible = ranking.rank_structures(colony, selected)
    counts = query.type_counts(colony)
    low, high = query.level_extremes(visible)
    level_sum = query.level_total(visible)
    total_levels = colony.total_levels()
    average = level_sum // len(visible) if visible else 0
    totals = totals_for(colony, visible)
    lines = [
        "COLONY {} TURN {}".format(colony.planet, colony.turn),
        "RES credits={} alloys={} energy={} science={} food={} pop={}/{}".format(
            colony.credits, colony.alloys, colony.energy, colony.science,
            colony.food, colony.pop, colony.capacity()
        ),
        "STRUCTS total={} shown={}".format(len(colony.structures), len(visible)),
        "TYPES hab={} lab={} mine={} reactor={} farm={}".format(
            counts["HAB"], counts["LAB"], counts["MINE"],
            counts["REACTOR"], counts["FARM"]
        ),
        "TOTAL prod_alloys={} prod_energy={} prod_science={} prod_food={} upkeep={}".format(
            totals["alloys"], totals["energy"], totals["science"],
            totals["food"], totals["upkeep"]
        ),
        "STAT avg_level={} min_level={} max_level={} top_id={} total_levels={}".format(
            average, low, high, visible[0].ident if visible else 0, total_levels
        ),
        "LIST",
    ]
    for item in visible:
        lines.append("S {} {} {} {}".format(
            item.ident, item.kind, item.level,
            ranking.structure_output(colony, item)
        ))
    lines.append("END")
    return "\n".join(lines)
