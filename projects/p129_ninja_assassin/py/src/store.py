"""Entity containers, mission state and target lookup primitives."""


class Target:
    """A single assassination mark living on the one dimensional corridor."""

    def __init__(self, tid, pos, pri, armor):
        self.tid = tid
        self.pos = pos
        self.pri = pri
        self.armor = armor
        self.alive = True


class Mission:
    """Whole mutable mission state; every command mutates exactly one of these."""

    def __init__(self, tiles, energy):
        self.tiles = tiles
        self.max_energy = energy
        self.energy = energy
        self.pos = 0
        self.noise = 0
        self.combo = 0
        self.kills = 0
        self.score = 0
        self.targets = []
        self.index = {}


def create_mission(tiles, energy):
    return Mission(tiles, energy)


def find_target(mission, tid):
    """Index lookup that returns None instead of raising on unknown ids."""
    if tid in mission.index:
        return mission.index[tid]
    return None


def add_target(mission, target):
    mission.targets.append(target)
    mission.index[target.tid] = target


def alive_targets(mission):
    return [t for t in mission.targets if t.alive]


def dead_targets(mission):
    return [t for t in mission.targets if not t.alive]


def target_value(mission, target):
    """Deterministic integer worth: reward, protection and distance to exit."""
    return target.pri * 100 + target.armor * 2 + (mission.tiles - target.pos)


def snapshot(mission):
    """Flat copy of every mutable scalar plus the target roster."""
    rows = []
    for t in mission.targets:
        rows.append((t.tid, t.pos, t.pri, t.armor, t.alive))
    return {
        "energy": mission.energy,
        "pos": mission.pos,
        "noise": mission.noise,
        "combo": mission.combo,
        "kills": mission.kills,
        "score": mission.score,
        "rows": rows,
    }


def restore(mission, snap):
    """Rebuild the roster from a snapshot so object identity never leaks."""
    mission.energy = snap["energy"]
    mission.pos = snap["pos"]
    mission.noise = snap["noise"]
    mission.combo = snap["combo"]
    mission.kills = snap["kills"]
    mission.score = snap["score"]
    mission.targets = []
    mission.index = {}
    for tid, pos, pri, armor, alive in snap["rows"]:
        t = Target(tid, pos, pri, armor)
        t.alive = alive
        add_target(mission, t)
