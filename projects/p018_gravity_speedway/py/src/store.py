"""Race state containers: vehicle registry, hazard table and undo snapshots."""

MAX_VEHICLES = 128
MAX_HAZARDS = 256
UNDO_LIMIT = 64


class Vehicle:
    def __init__(self, vid, accel, handling, mass, energy):
        self.id = vid
        self.accel = accel
        self.handling = handling
        self.mass = mass
        self.pos = 0
        self.speed = 0
        self.energy = energy
        self.spins = 0
        self.status = "READY"
        self.finish_tick = 0

    def clone(self):
        other = Vehicle(self.id, self.accel, self.handling, self.mass, self.energy)
        other.pos = self.pos
        other.speed = self.speed
        other.spins = self.spins
        other.status = self.status
        other.finish_tick = self.finish_tick
        return other


class Snapshot:
    def __init__(self, label, track_len, base_energy, tick, total_steps):
        self.label = label
        self.track_len = track_len
        self.base_energy = base_energy
        self.tick = tick
        self.total_steps = total_steps
        self.vehicles = []
        self.hazards = []


class RaceState:
    def __init__(self):
        self.initialized = False
        self.track_len = 0
        self.base_energy = 0
        self.tick = 0
        self.total_steps = 0
        self.vehicles = {}
        self.hazards = {}
        self.undo = []

    def reset(self, track_len, energy):
        self.initialized = True
        self.track_len = track_len
        self.base_energy = energy
        self.tick = 0
        self.total_steps = 0
        self.vehicles = {}
        self.hazards = {}
        self.undo = []

    def find(self, vid):
        return self.vehicles.get(vid)

    def add(self, vid, accel, handling, mass):
        if vid in self.vehicles:
            return "ERR DUP"
        if len(self.vehicles) >= MAX_VEHICLES:
            return "ERR RANGE"
        self.vehicles[vid] = Vehicle(vid, accel, handling, mass, self.base_energy)
        return "OK"

    def hazard_level(self, sector):
        if sector in self.hazards:
            return self.hazards[sector]
        return 0

    def set_hazard(self, sector, level):
        old = self.hazard_level(sector)
        if level > old:
            self.hazards[sector] = level

    def capture(self, label):
        snap = Snapshot(label, self.track_len, self.base_energy, self.tick, self.total_steps)
        for vid in sorted(self.vehicles):
            snap.vehicles.append(self.vehicles[vid].clone())
        for key in sorted(self.hazards):
            snap.hazards.append((key, self.hazards[key]))
        self.undo.append(snap)
        if len(self.undo) > UNDO_LIMIT:
            del self.undo[0]

    def restore(self):
        if not self.undo:
            return None
        snap = self.undo.pop()
        self.track_len = snap.track_len
        self.base_energy = snap.base_energy
        self.tick = snap.tick
        self.total_steps = snap.total_steps
        self.vehicles = {}
        for veh in snap.vehicles:
            self.vehicles[veh.id] = veh.clone()
        self.hazards = {}
        for pair in snap.hazards:
            self.hazards[pair[0]] = pair[1]
        return snap.label

    def ids(self):
        return sorted(self.vehicles)


def vehicle_score(veh, track_len):
    value = veh.pos * 100 + veh.speed * 10 + veh.energy * 2 - veh.spins * 50
    if veh.status == "FINISHED":
        value += track_len * 50 + 5000 - veh.finish_tick * 10
    if value < 0:
        return 0
    return value
