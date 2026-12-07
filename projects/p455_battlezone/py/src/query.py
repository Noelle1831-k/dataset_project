"""Single-tank inspection and reusable filter predicates."""

from parser import EngineError, expect_args, parse_id
import store


def query_tank(state, args):
    """Render one active tank in the stable TANK field order."""
    expect_args(args, 1)
    store.require_ready(state)
    entity_id = parse_id(args[0])
    tank = store.find_tank(state, entity_id)
    if tank is None:
        raise EngineError("NOTFOUND")
    return ("TANK {} {} {} {} {} {} {} {} {} {} {}".format(
        tank["id"], tank["team"], tank["x"], tank["y"], tank["type"],
        tank["hp"], tank["maxhp"], tank["ammo"], tank["shield"],
        tank["kills"], tank["damage"]))


def select_tanks(state, team, kind):
    """Filter active tanks by optional team and class criteria."""
    selected = []
    for tank in state["tanks"].values():
        if team != "ALL" and tank["team"] != team:
            continue
        if kind != "ALL" and tank["type"] != kind:
            continue
        selected.append(tank)
    return selected
