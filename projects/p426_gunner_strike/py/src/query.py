"""Read queries: live state rendering and roster predicate selection."""

import store


def state_line(state):
    if not state["init"]:
        return "ERR NOINIT"
    return (
        "STATE tick={0} hp={1}/{2} ammo={3} score={4} x={5} kills={6} "
        "combo={7} best={8} power={9} armor={10} ammo_up={11}"
    ).format(
        state["tick"], state["hp"], state["maxhp"], state["ammo"],
        state["score"], state["x"], state["kills"], state["combo"],
        state["best"], state["power"], state["armor"], state["ammo_up"],
    )


def select(state, mode):
    enemies = state["enemies"]
    if mode == "all":
        return list(enemies)
    if mode == "alive":
        alive = []
        for record in enemies:
            if record["alive"]:
                alive.append(record)
        return alive
    if mode == "dead":
        dead = []
        for record in enemies:
            if not record["alive"]:
                dead.append(record)
        return dead
    return None


def alive_summary(state):
    alive = select(state, "alive")
    total_hp = 0
    for record in alive:
        total_hp += record["hp"]
    return len(alive), total_hp


def dead_summary(state):
    dead = select(state, "dead")
    total_reward = 0
    for record in dead:
        total_reward += record["reward"]
    return len(dead), total_reward


def roster_count(state):
    return store.roster_size(state)
