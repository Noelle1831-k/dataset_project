"""Indexed in-memory scale repository and aggregate counters."""

MAX_SCALES = 64


class RegistryError(Exception):
    """A repository-level failure with a stable output code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


class Registry:
    """Id-indexed catalog with deterministic export and restore."""

    def __init__(self):
        self.items = {}
        self.revision = 0

    def count(self):
        """Current number of live scales."""
        return len(self.items)

    def get(self, scale_id):
        """Look up one entity or return None."""
        return self.items.get(scale_id)

    def all_scales(self):
        """Return entities ordered by identifier."""
        return [self.items[key] for key in sorted(self.items)]

    def add(self, scale):
        """Insert a new entity after duplicate/capacity checks."""
        if scale.scale_id in self.items:
            raise RegistryError("EXISTS")
        if len(self.items) >= MAX_SCALES:
            raise RegistryError("FULL")
        self.items[scale.scale_id] = scale

    def replace(self, scale):
        """Replace an existing entity in place by identifier."""
        if scale.scale_id not in self.items:
            raise RegistryError("NOT_FOUND")
        self.items[scale.scale_id] = scale

    def remove(self, scale_id):
        """Delete an entity and return its former value."""
        scale = self.items.pop(scale_id, None)
        if scale is None:
            raise RegistryError("NOT_FOUND")
        return scale

    def export_state(self):
        """Return a deep-enough snapshot for transaction history."""
        return {
            "revision": self.revision,
            "scales": [scale.to_state() for scale in self.all_scales()],
        }

    def load_state(self, state):
        """Replace the entire registry from a journal snapshot."""
        from domain import Scale

        self.items = {}
        for row in state["scales"]:
            scale = Scale.from_state(row)
            self.items[scale.scale_id] = scale
        self.revision = state["revision"]
