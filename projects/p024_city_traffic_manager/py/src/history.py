"""Inverse action log powering the UNDO command."""

ADD, DROP, SIGNAL, STEP = "ADD", "DROP", "SIGNAL", "STEP"


class Action:
    """One reversible state transition."""

    def __init__(self, kind, payload):
        self.kind = kind
        self.payload = payload


class Recorder:
    """LIFO stack of inverse actions; UNDO itself is never recorded."""

    def __init__(self):
        self.stack = []

    def record_add(self, road_id, cost):
        self.stack.append(Action(ADD, {"id": road_id, "cost": cost}))

    def record_drop(self, road, index, refund):
        self.stack.append(Action(DROP, {"road": road, "index": index,
                                        "refund": refund}))

    def record_signal(self, node, previous):
        self.stack.append(Action(SIGNAL, {"node": node, "prev": previous}))

    def record_step(self, snapshot):
        self.stack.append(Action(STEP, snapshot))

    def undo(self, city):
        """Apply the inverse of the newest action; None when the log is empty."""
        if len(self.stack) == 0:
            return None
        action = self.stack.pop()
        if action.kind == ADD:
            index = city.road_index(action.payload["id"])
            if index >= 0:
                city.drop_road(index)
            city.budget += action.payload["cost"]
        elif action.kind == DROP:
            city.insert_road(action.payload["index"], action.payload["road"])
            city.budget -= action.payload["refund"]
        elif action.kind == SIGNAL:
            node = action.payload["node"]
            previous = action.payload["prev"]
            if previous is None:
                city.clear_signal(node)
            else:
                city.set_signal(node, previous["green"], previous["cycle"])
        else:
            _replay_step(city, action.payload)
        return action.kind


def snapshot_step(city, moved_before):
    """Freeze counters so STEP can be rolled back exactly."""
    roads = []
    for road in city.roads:
        roads.append([road["queue"], road["flow"], road["moved"]])
    return {"tick": city.tick, "arrived": city.arrived,
            "moved": city.moved, "delay": city.delay, "peak": city.peak,
            "moved_before": moved_before, "roads": roads}


def _replay_step(city, snap):
    city.tick = snap["tick"]
    city.arrived = snap["arrived"]
    city.moved = snap["moved"]
    city.delay = snap["delay"]
    city.peak = snap["peak"]
    saved = snap["roads"]
    index = 0
    while index < len(city.roads) and index < len(saved):
        road = city.roads[index]
        road["queue"] = saved[index][0]
        road["flow"] = saved[index][1]
        road["moved"] = saved[index][2]
        index += 1
