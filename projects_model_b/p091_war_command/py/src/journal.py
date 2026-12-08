"""Bounded transactional snapshots and deterministic rollback replay."""
from domain import World


class JournalLog:
    """Stores pre-mutation snapshots for the most recent successful actions."""

    def __init__(self, limit=32):
        self.limit = limit
        self.history = []

    def clear(self):
        self.history.clear()

    def depth(self):
        return len(self.history)

    def record(self, world, registry):
        world_copy = World(world.initialized, world.supply, world.capacity, world.tick)
        entry = (world_copy, registry.snapshot())
        self.history.append(entry)
        while len(self.history) > self.limit:
            self.history.pop(0)

    def restore_last(self, steps, world, registry):
        if steps < 1 or steps > len(self.history):
            return False
        index = len(self.history) - steps
        saved_world, saved_units = self.history[index]
        world.initialized = saved_world.initialized
        world.supply = saved_world.supply
        world.capacity = saved_world.capacity
        world.tick = saved_world.tick
        registry.restore(saved_units)
        del self.history[index:]
        return True

    def rollback(self, parsed, world, registry):
        if not world.initialized:
            return False, ["ERR NO_INIT"]
        from lexer import parse_int, require_keys
        if require_keys(parsed, ("steps",)):
            return False, ["ERR SYNTAX"]
        steps, err = parse_int(parsed.args["steps"], 1, 32)
        if err:
            return False, [f"ERR {err}"]
        if not self.restore_last(steps, world, registry):
            return False, ["ERR HISTORY"]
        return True, [f"OK ROLLBACK steps={steps} tick={world.tick} "
                      f"units={registry.count()}"]
