class Body:
    __slots__ = ("body_id", "mass", "x", "y", "vx", "vy")

    def __init__(self, body_id, mass, x, y, vx, vy):
        self.body_id = body_id
        self.mass = mass
        self.x = x
        self.y = y
        self.vx = vx
        self.vy = vy

    def clone(self):
        return Body(self.body_id, self.mass, self.x, self.y, self.vx, self.vy)

    def speed2(self):
        return self.vx * self.vx + self.vy * self.vy

    def energy(self):
        return self.mass * self.speed2()


class Environment:
    def __init__(self, env_id, width, height, gravity, friction):
        self.env_id = env_id
        self.width = width
        self.height = height
        self.gravity = gravity
        self.friction = friction
        self.tick = 0
        self.bodies = {}
        self.history = []

    def body_list(self):
        return list(self.bodies.values())

    def clone_bodies(self):
        return {key: body.clone() for key, body in self.bodies.items()}


class Snapshot:
    __slots__ = ("tick", "bodies")

    def __init__(self, tick, bodies):
        self.tick = tick
        self.bodies = bodies


def create_environment(environments, env_id, width, height, gravity, friction):
    env = Environment(env_id, width, height, gravity, friction)
    environments[env_id] = env
    return env


def get_environment(environments, env_id):
    return environments.get(env_id)


def get_body(env, body_id):
    return env.bodies.get(body_id)


def add_body(env, body):
    env.bodies[body.body_id] = body


def remove_body(env, body_id):
    return env.bodies.pop(body_id, None)


def snapshot_environment(env):
    return Snapshot(env.tick, env.clone_bodies())


def restore_environment(env, snapshot):
    env.tick = snapshot.tick
    env.bodies = snapshot.bodies


def environment_summary(env):
    return (env.env_id, env.width, env.height, env.gravity, env.friction,
            len(env.bodies), env.tick)
