from domain import clone_grid


class JournalLog:
    """Per-texture undo stack plus a compact transaction trace."""
    def __init__(self):
        self.history = {}
        self.events = []

    def record(self, texture, action):
        self.history.setdefault(texture.ident, []).append(clone_grid(texture))
        self.events.append((texture.ident, action, len(self.history[texture.ident])))

    def depth(self, texture):
        return len(self.history.get(texture.ident, []))

    def restore(self, texture, steps):
        from lexer import ProtocolError
        stack = self.history.get(texture.ident, [])
        if not stack:
            raise ProtocolError("EMPTY")
        if steps > len(stack):
            raise ProtocolError("RANGE")
        previous = stack[-steps]
        del stack[len(stack) - steps:]
        texture.grid = list(previous)
        texture.revision += 1
        self.events.append((texture.ident, "ROLLBACK", depth_for(texture, self)))
        return texture.grid

    def trace_size(self):
        return len(self.events)


def depth_for(texture, journal):
    return journal.depth(texture)
