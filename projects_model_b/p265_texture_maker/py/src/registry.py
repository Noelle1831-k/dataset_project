class Registry:
    """Indexed texture repository with deterministic insertion order."""
    def __init__(self):
        self.items = {}
        self.created = 0

    def add(self, texture):
        if texture.ident in self.items:
            return False
        self.items[texture.ident] = texture
        self.created += 1
        return True

    def has(self, ident):
        return ident in self.items

    def get(self, ident):
        from lexer import ProtocolError
        if ident not in self.items:
            raise ProtocolError("NOT_FOUND")
        return self.items[ident]

    def all(self):
        return [self.items[key] for key in sorted(self.items)]

    def count(self):
        return len(self.items)
