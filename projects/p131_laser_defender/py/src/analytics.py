import ranking
import store


def state_line(state):
    ship = state["ship"]
    status = "DESTROYED" if store.ship_down(state) else "ACTIVE"
    return (
        "STATE " + status +
        " hull=" + str(ship["hull"]) +
        " maxhull=" + str(ship["max_hull"]) +
        " energy=" + str(ship["energy"]) +
        " maxenergy=" + str(ship["max_energy"]) +
        " shield=" + str(ship["shield"]) +
        " laser=" + str(ship["laser"]) +
        " x=" + str(ship["x"]) + " y=" + str(ship["y"]) +
        " tick=" + str(state["tick"]) +
        " score=" + str(state["score"]) +
        " kills=" + str(state["kills"]) +
        " damage=" + str(state["damage"])
    )


def stats_line(state):
    enemies = 0
    obstacles = 0
    powerups = 0
    total_hp = 0
    for entity in state["entities"]:
        if entity["kind"] == "E":
            enemies += 1
            total_hp += entity["hp"]
        elif entity["kind"] == "O":
            obstacles += 1
        else:
            powerups += 1
    total_threat, average, median, high, maximum = ranking.threat_summary(state)
    nearest = ranking.nearest_enemy(state)
    return (
        "STATS enemies=" + str(enemies) +
        " obstacles=" + str(obstacles) +
        " powerups=" + str(powerups) +
        " total_hp=" + str(total_hp) +
        " total_threat=" + str(total_threat) +
        " avg_threat=" + str(average) +
        " median_threat=" + str(median) +
        " max_threat=" + str(maximum) +
        " high_threat=" + str(high) +
        " nearest=" + str(nearest) +
        " score=" + str(state["score"]) +
        " kills=" + str(state["kills"]) +
        " damage=" + str(state["damage"]) +
        " tick=" + str(state["tick"])
    )
