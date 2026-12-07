"""Predicate filtering, canonical ordering and top-K leaderboards."""
import domain
import lexer


def select_exercises(registry, pairs):
    """Apply optional muscle/level/equip/maxdur predicates, sorted canonically."""
    lexer.require(pairs, (), ("muscle", "level", "equip", "maxdur"))
    muscle = "ANY"
    if "muscle" in pairs:
        muscle = lexer.as_enum(pairs, "muscle", domain.MUSCLES + ("ANY",))
    level = lexer.as_int(pairs, "level", 1, 5) if "level" in pairs else None
    equip = lexer.as_enum(pairs, "equip", domain.EQUIPS) if "equip" in pairs else None
    maxdur = lexer.as_int(pairs, "maxdur", 0, 200) if "maxdur" in pairs else None
    picks = []
    for ex in registry.exercises.values():
        if muscle != "ANY" and ex["muscle"] != muscle:
            continue
        if level is not None and ex["level"] != level:
            continue
        if equip is not None and ex["equip"] != equip:
            continue
        if maxdur is not None and ex["dur"] > maxdur:
            continue
        picks.append(ex)
    picks.sort(key=lambda ex: (ex["level"], ex["dur"], ex["id"]))
    return picks


def render_search(registry, pairs):
    """Render matching exercises plus a count trailer."""
    picks = select_exercises(registry, pairs)
    lines = [f"EX id={ex['id']} name={ex['name']} muscle={ex['muscle']} "
             f"level={ex['level']} equip={ex['equip']} dur={ex['dur']}" for ex in picks]
    lines.append(f"OK SEARCH count={len(picks)}")
    return lines


def render_board(registry, pairs):
    """Top-K clients by volume, sessions, then id; goal filter optional."""
    lexer.require(pairs, ("n",), ("goal",))
    limit = lexer.as_int(pairs, "n", 1, 20)
    goal = lexer.as_enum(pairs, "goal", domain.GOALS) if "goal" in pairs else None
    rows = [client for client in registry.clients.values()
            if client["total"] > 0 and (goal is None or client["goal"] == goal)]
    rows.sort(key=lambda client: (-client["total"], -client["count"], client["id"]))
    picked = rows[:limit]
    lines = [f"RANK pos={pos + 1} id={client['id']} goal={client['goal']} "
             f"volume={client['total']} sessions={client['count']}"
             for pos, client in enumerate(picked)]
    lines.append(f"OK BOARD count={len(picked)} volume={registry.total_volume()}")
    return lines
