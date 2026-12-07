from lexer import ProtocolError, decode_id, to_int
from domain import create_texture, checksum, clamp8, hash32
from journal import JournalLog


class OperationEngine:
    """Stateful texture operations with explicit validation and journaling."""
    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def create(self, args):
        ident = decode_id(args[0])
        width = to_int(args[1], 1, 64)
        height = to_int(args[2], 1, 64)
        seed = to_int(args[3], 0, 2147483647)
        texture = create_texture(ident, width, height, seed)
        if not self.registry.add(texture):
            raise ProtocolError("EXISTS")
        return ["OK CREATE {} {} {}".format(ident, width, height)]

    def brush(self, args):
        texture = self.registry.get(decode_id(args[0]))
        x = to_int(args[1], 0, texture.width - 1)
        y = to_int(args[2], 0, texture.height - 1)
        radius = to_int(args[3], 0, 16)
        value = to_int(args[4], 0, 255)
        mode = args[5].upper()
        if mode not in ("SET", "ADD", "SUB", "MAX"):
            raise ProtocolError("MODE")
        self.journal.record(texture, "BRUSH")
        changed = 0
        for py in range(max(0, y - radius), min(texture.height, y + radius + 1)):
            for px in range(max(0, x - radius), min(texture.width, x + radius + 1)):
                if (px - x) ** 2 + (py - y) ** 2 > radius * radius:
                    continue
                old = texture.pixel(px, py)
                if mode == "SET":
                    new = value
                elif mode == "ADD":
                    new = clamp8(old + value)
                elif mode == "SUB":
                    new = clamp8(old - value)
                else:
                    new = max(old, value)
                if new != old:
                    texture.store(px, py, new)
                    changed += 1
        texture.revision += 1
        return ["OK BRUSH {} {} {}".format(texture.ident, changed, checksum(texture))]

    def noise(self, args):
        texture = self.registry.get(decode_id(args[0]))
        scale = to_int(args[1], 1, 32)
        intensity = to_int(args[2], 0, 128)
        bias = to_int(args[3], -64, 64)
        self.journal.record(texture, "NOISE")
        span = 2 * intensity + 1
        changed = 0
        for y in range(texture.height):
            for x in range(texture.width):
                cell = hash32(x // scale, y // scale, texture.seed, 11)
                delta = cell % span - intensity + bias
                old = texture.pixel(x, y)
                new = clamp8(old + delta)
                if new != old:
                    texture.store(x, y, new)
                    changed += 1
        texture.revision += 1
        mini = min(texture.grid)
        maxi = max(texture.grid)
        return ["OK NOISE {} {} {} {}".format(texture.ident, changed, mini, maxi)]

    def blend(self, args):
        target = self.registry.get(decode_id(args[0]))
        source = self.registry.get(decode_id(args[1]))
        mode = args[2].upper()
        weight = to_int(args[3], 0, 100)
        if mode not in ("MIX", "ADD", "MUL", "DIFF"):
            raise ProtocolError("MODE")
        if target.width != source.width or target.height != source.height:
            raise ProtocolError("STATE")
        self.journal.record(target, "BLEND")
        for y in range(target.height):
            for x in range(target.width):
                a = target.pixel(x, y)
                b = source.pixel(x, y)
                if mode == "MIX":
                    new = (a * weight + b * (100 - weight)) // 100
                elif mode == "ADD":
                    new = min(255, a + b)
                elif mode == "MUL":
                    new = (a * b) // 255
                else:
                    new = abs(a - b)
                target.store(x, y, new)
        target.revision += 1
        return ["OK BLEND {} {} {}".format(target.ident, mode, checksum(target))]

    def rollback(self, args):
        texture = self.registry.get(decode_id(args[0]))
        steps = to_int(args[1], 1, 100)
        self.journal.restore(texture, steps)
        return ["OK ROLLBACK {} {} {}".format(texture.ident, steps, checksum(texture))]
