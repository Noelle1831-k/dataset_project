"""Listing, predicate filtering and ship-state reporting."""

from parser import KINDS, err, kind_index
from store import alive_count, alive_enemies


def handle_list(game, tokens):
    if len(tokens) != 2:
        return [err("ARGS")]
    wanted = tokens[1]
    kind = -1
    if wanted != "ALL":
        kind = kind_index(wanted)
        if kind < 0:
            return [err("KIND")]
    rows = []
    for enemy in alive_enemies(game):
        if kind >= 0 and enemy["kind"] != kind:
            continue
        rows.append(enemy)
    rows.sort(key=lambda item: item["id"])
    lines = [f"OK LIST {len(rows)}"]
    for enemy in rows:
        lines.append(f"{enemy['id']} {KINDS[enemy['kind']]} {enemy['x']} "
                     f"{enemy['y']} {enemy['hp']} {enemy['bounty']}")
    return lines


def handle_state(game, history, tokens):
    if len(tokens) != 1:
        return [err("ARGS")]
    return [f"OK STATE level={game.level} hp={game.hp} maxhp={game.max_hp} "
            f"weapon={game.weapon} shield={game.shield} engine={game.engine} "
            f"credits={game.credits} kills={game.kills} "
            f"alive={alive_count(game)} depth={history.depth()}"]
