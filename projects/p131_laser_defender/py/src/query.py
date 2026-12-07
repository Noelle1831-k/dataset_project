import analytics
import ranking


def _dist(entity, state):
    return ranking.chebyshev(entity["x"], entity["y"], state["ship"]["x"], state["ship"]["y"])


def query_state(state):
    return [analytics.state_line(state)]


def query_list(state):
    lines = []
    entities = sorted(state["entities"], key=lambda item: item["id"])
    lines.append("LIST " + str(len(entities)))
    for entity in entities:
        lines.append(
            "ENTITY " + entity["id"] + " " + entity["kind"] +
            " x=" + str(entity["x"]) + " y=" + str(entity["y"]) +
            " hp=" + str(entity["hp"]) + " maxhp=" + str(entity["max_hp"]) +
            " threat=" + str(entity["threat"]) + " dist=" + str(_dist(entity, state))
        )
    return lines


def query_rank(state):
    selected = ranking.top_enemies(state, 5)
    lines = ["RANK " + str(len(selected))]
    position = 1
    for entity in selected:
        lines.append(
            "R " + str(position) + " " + entity["id"] +
            " threat=" + str(entity["threat"]) +
            " hp=" + str(entity["hp"]) +
            " dist=" + str(_dist(entity, state))
        )
        position += 1
    return lines


def query_near(state, x_value, y_value, radius):
    hits = []
    for entity in state["entities"]:
        distance = ranking.chebyshev(entity["x"], entity["y"], x_value, y_value)
        if distance <= radius:
            hits.append((distance, entity["id"], entity))
    hits.sort(key=lambda item: (item[0], item[1]))
    lines = ["NEAR " + str(len(hits))]
    for distance, entity_id, entity in hits:
        lines.append(
            "N " + entity_id + " " + entity["kind"] +
            " dist=" + str(distance) + " hp=" + str(entity["hp"])
        )
    return lines


def query_stats(state):
    return [analytics.stats_line(state)]
