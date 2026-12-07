"""Core world state: entity container, projectile pool and grid bounds."""

MAX_ENTITIES = 500
MAX_PROJECTILES = 200


class Entity:
    """One ship, alien, boss or power-up on the grid."""

    def __init__(self, eid, kind, x, y, hp, score):
        self.eid = eid
        self.kind = kind
        self.x = x
        self.y = y
        self.hp = hp
        self.score = score
        self.active = 1


class Shot:
    """A travelling projectile with a fixed vertical delta."""

    def __init__(self, pid, owner, x, y, dy, power):
        self.pid = pid
        self.owner = owner
        self.x = x
        self.y = y
        self.dy = dy
        self.power = power


class World:
    """Mutable simulation state plus run-wide counters."""

    def __init__(self):
        self.inited = 0
        self.width = 10
        self.height = 10
        self.tick = 0
        self.entities = []
        self.shots = []
        self.score = 0
        self.kills = 0
        self.losses = 0
        self.next_pid = 1

    def reset(self, width, height):
        """Install a fresh run; identifiers restart from one."""
        self.inited = 1
        self.width = width
        self.height = height
        self.tick = 0
        self.entities = []
        self.shots = []
        self.score = 0
        self.kills = 0
        self.losses = 0
        self.next_pid = 1

    def find(self, eid):
        """Linear lookup by identifier; None when absent."""
        for ent in self.entities:
            if ent.eid == eid:
                return ent
        return None

    def find_shot(self, pid):
        """Projectile lookup used by collision resolution."""
        for shot in self.shots:
            if shot.pid == pid:
                return shot
        return None

    def active_count(self):
        """Number of entities still participating in combat."""
        n = 0
        for ent in self.entities:
            if ent.active:
                n += 1
        return n

    def kind_count(self, kind):
        """Count active entities of a single kind."""
        n = 0
        for ent in self.entities:
            if ent.active and ent.kind == kind:
                n += 1
        return n

    def clamp(self, val):
        """Clamp a coordinate to the horizontal grid extent."""
        if val < 0:
            return 0
        if val > self.width - 1:
            return self.width - 1
        return val

    def clamp_y(self, val):
        """Clamp a coordinate to the vertical grid extent."""
        if val < 0:
            return 0
        if val > self.height - 1:
            return self.height - 1
        return val
