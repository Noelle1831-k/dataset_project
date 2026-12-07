"""Campaign rollups and canonical renderers for reports and rankings."""
import domain
import search


def owned_summary(registry, empire):
    """Compute stable aggregates for the current empire position."""
    owned = registry.owned()
    total_value = sum(t.value for t in owned)
    total_power = sum(t.power() for t in owned)
    count = len(owned)
    return {
        "owned": count,
        "value": total_value,
        "power": total_power,
        "average": total_value // count if count else 0,
    }


def report_lines(registry, empire):
    """Render the REPORT aggregate plus a top-three owned-region ranking."""
    stats = owned_summary(registry, empire)
    first = (f"REPORT TURN={empire.turn} GOLD={empire.gold} TROOPS={empire.troops} "
             f"CAPACITY={empire.capacity} OWNED={stats['owned']} "
             f"CAPTURED={empire.captured} VALUE={stats['value']} "
             f"POWER={stats['power']} AVERAGE={stats['average']}")
    lines = [first]
    for territory in search.leaderboard(registry, 3):
        lines.append(f"RANK id={territory.tid} value={territory.value} "
                     f"defense={territory.defense} terrain={territory.terrain}")
    return lines


def error_line(code):
    """Normalize an internal status code into the public error protocol."""
    if code.startswith("ERR "):
        return code
    return "ERR " + code
