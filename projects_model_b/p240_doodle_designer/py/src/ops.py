"""Stateful doodle operations and their policy checks."""

from domain import MAX_BRUSH, MAX_LAYERS, MAX_Z, clip_area, clone_layer, ink_from_area, make_layer


class OpsError(Exception):
    """Operation-level failure mapped to a stable ERR code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


class OperationEngine:
    """Applies layer mutations and records their before-images."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def create(self, layer_id, width, height):
        if self.registry.has(layer_id):
            raise OpsError("DUPLICATE")
        if self.registry.count() >= MAX_LAYERS or self.registry.next_z() > MAX_Z:
            raise OpsError("ARG")
        layer = make_layer(layer_id, width, height, self.registry.next_z())
        self.registry.add(layer)
        self.journal.record("CREATE", layer_id, None)
        return "OK CREATE id=%s z=%d" % (layer_id, layer.z)

    def stroke(self, layer_id, x, y, size, opacity):
        layer = self.registry.get(layer_id)
        if layer is None:
            raise OpsError("NOT_FOUND")
        if x >= layer.width or y >= layer.height or size > MAX_BRUSH:
            raise OpsError("ARG")
        before = clone_layer(layer)
        area = clip_area(x, y, layer.width, layer.height, size)
        layer.coverage += ink_from_area(area, opacity)
        layer.strokes += 1
        self.journal.record("STROKE", layer_id, before)
        return "OK STROKE id=%s coverage=%d" % (layer_id, layer.coverage)

    def erase(self, layer_id, x, y, size):
        layer = self.registry.get(layer_id)
        if layer is None:
            raise OpsError("NOT_FOUND")
        if x >= layer.width or y >= layer.height or size > MAX_BRUSH:
            raise OpsError("ARG")
        before = clone_layer(layer)
        area = clip_area(x, y, layer.width, layer.height, size)
        layer.coverage = max(0, layer.coverage - area)
        layer.erases += 1
        self.journal.record("ERASE", layer_id, before)
        return "OK ERASE id=%s coverage=%d" % (layer_id, layer.coverage)

    def reorder(self, layer_id, z):
        layer = self.registry.get(layer_id)
        if layer is None:
            raise OpsError("NOT_FOUND")
        before = clone_layer(layer)
        layer.z = z
        self.journal.record("REORDER", layer_id, before)
        return "OK REORDER id=%s z=%d" % (layer_id, z)
