"""Stateful collage mutations, validation and policy thresholds."""
from domain import MAX_ITEMS, Photo, outer_dims, visible_area
from lexer import FRAMES, decode_choice, decode_field, decode_int, valid_id


class OperationEngine:
    def __init__(self, registry):
        self.registry = registry
        self.mutated = False

    def _start(self):
        self.mutated = False

    @staticmethod
    def _fail(code):
        return False, ["ERR " + code]

    def _done(self, lines):
        self.mutated = True
        return True, lines

    def register(self, args):
        self._start()
        if len(args) != 4:
            return self._fail("BAD_ARGS")
        photo_id, width_tok, height_tok, frame_tok = args
        if not valid_id(photo_id):
            return self._fail("BAD_ARGS")
        width = decode_int(width_tok, 1, 4000)
        height = decode_int(height_tok, 1, 4000)
        frame = decode_choice(frame_tok, FRAMES)
        if width is None or height is None or frame is None:
            return self._fail("BAD_ARGS")
        if self.registry.find(photo_id) is not None:
            return self._fail("DUP_ID")
        if self.registry.count() >= MAX_ITEMS:
            return self._fail("CAPACITY")
        photo = Photo(photo_id, width, height, frame)
        self.registry.add(photo)
        return self._done([f"OK REGISTER id={photo_id} native={width}x{height} frame={frame}"])

    def place(self, args):
        self._start()
        if len(args) != 5:
            return self._fail("BAD_ARGS")
        photo_id, x_tok, y_tok, scale_tok, layer_tok = args
        if not valid_id(photo_id):
            return self._fail("BAD_ARGS")
        photo = self.registry.find(photo_id)
        if photo is None:
            return self._fail("NOT_FOUND")
        if photo.placed:
            return self._fail("ALREADY_PLACED")
        x = decode_int(x_tok, -12000, 12000)
        y = decode_int(y_tok, -12000, 12000)
        scale = decode_int(scale_tok, 1000, 20000)
        layer = decode_int(layer_tok, 0, 9)
        if x is None or y is None or scale is None or layer is None:
            return self._fail("BAD_ARGS")
        photo.x, photo.y, photo.scale_bp, photo.layer = x, y, scale, layer
        photo.placed = True
        width, height, _ = outer_dims(photo)
        area = visible_area(photo)
        return self._done([f"OK PLACE id={photo_id} outer={width}x{height} area={area} layer={layer}"])

    def update(self, args):
        self._start()
        if len(args) < 2 or len(args) > 7:
            return self._fail("BAD_ARGS")
        photo_id = args[0]
        if not valid_id(photo_id):
            return self._fail("BAD_ARGS")
        changes = {}
        for fragment in args[1:]:
            key, raw = decode_field(fragment)
            if key is None or key in changes or key not in ("frame", "scale", "layer", "x", "y", "rotation"):
                return self._fail("BAD_ARGS")
            if key == "frame":
                value = decode_choice(raw, FRAMES)
            elif key == "rotation":
                value = decode_int(raw, 0, 270)
                if value not in (0, 90, 180, 270):
                    value = None
            elif key == "scale":
                value = decode_int(raw, 1000, 20000)
            elif key == "layer":
                value = decode_int(raw, 0, 9)
            else:
                value = decode_int(raw, -12000, 12000)
            if value is None:
                return self._fail("BAD_ARGS")
            changes[key] = value
        photo = self.registry.find(photo_id)
        if photo is None:
            return self._fail("NOT_FOUND")
        if not photo.placed and any(key != "frame" for key in changes):
            return self._fail("NOT_PLACED")
        for key, value in changes.items():
            setattr(photo, "scale_bp" if key == "scale" else key, value)
        width, height, _ = outer_dims(photo)
        area = visible_area(photo)
        return self._done([f"OK UPDATE id={photo_id} frame={photo.frame} scale={photo.scale_bp} "
                           f"layer={photo.layer} x={photo.x} y={photo.y} rot={photo.rotation} "
                           f"outer={width}x{height} area={area}"])

    def remove(self, args):
        self._start()
        if len(args) != 1 or not valid_id(args[0]):
            return self._fail("BAD_ARGS")
        photo_id = args[0]
        if not self.registry.remove(photo_id):
            return self._fail("NOT_FOUND")
        return self._done([f"OK REMOVE id={photo_id}"])
