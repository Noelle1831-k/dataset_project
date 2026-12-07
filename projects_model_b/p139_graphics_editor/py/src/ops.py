"""Stateful mutation engine: creation, edit policies, removal, and undo."""
from domain import (FILTER_CODES, MAX_DIM, MAX_SHAPES, MAX_TEXT, in_range,
                    new_image, stamp, state_name, valid_filter, valid_shape)
from lexer import parse_int, valid_id


class OperationEngine:
    """Apply protocol mutations against a registry and its journal."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def create(self, tokens):
        if len(tokens) != 5:
            return "ERR SYNTAX"
        image_id = tokens[1]
        if not valid_id(image_id):
            return "ERR ID"
        width = parse_int(tokens[2])
        height = parse_int(tokens[3])
        background = parse_int(tokens[4])
        if width is None or height is None or background is None:
            return "ERR TYPE"
        if not in_range(width, 1, MAX_DIM) or not in_range(height, 1, MAX_DIM):
            return "ERR RANGE"
        if not in_range(background, 0, 255):
            return "ERR RANGE"
        if self.registry.contains(image_id):
            return "ERR EXISTS"
        image = new_image(image_id, width, height, background)
        self.registry.create(image)
        return "OK NEW id=%s rev=0 w=%d h=%d bg=%d" % (
            image_id, width, height, background)

    def edit(self, tokens):
        if len(tokens) < 4:
            return "ERR SYNTAX"
        image_id = tokens[1]
        operation = tokens[2].upper()
        if not valid_id(image_id):
            return "ERR ID"
        image = self.registry.get(image_id)
        if image is None:
            return "ERR NOT_FOUND"
        if not image.active:
            return "ERR STATE"
        if operation == "CROP":
            return self._crop(image, tokens)
        if operation == "RESIZE":
            return self._resize(image, tokens)
        if operation == "ROTATE":
            return self._rotate(image, tokens)
        if operation == "BRIGHT":
            return self._tone(image, tokens, "BRIGHT")
        if operation == "CONTRAST":
            return self._tone(image, tokens, "CONTRAST")
        if operation == "FILTER":
            return self._filter(image, tokens)
        if operation == "TEXT":
            return self._text(image, tokens)
        if operation == "SHAPE":
            return self._shape(image, tokens)
        return "ERR ARG"

    def _finish(self, image, operation, first=0, second=0):
        stamp(image, operation, first, second)
        return "OK EDIT id=%s rev=%d op=%s w=%d h=%d" % (
            image.id, image.revision, operation, image.width, image.height)

    def _crop(self, image, tokens):
        if len(tokens) != 5:
            return "ERR SYNTAX"
        width = parse_int(tokens[3])
        height = parse_int(tokens[4])
        if width is None or height is None:
            return "ERR TYPE"
        if not in_range(width, 1, image.width) or not in_range(height, 1, image.height):
            return "ERR STATE"
        self.journal.record(image)
        image.width, image.height = width, height
        return self._finish(image, "CROP", width, height)

    def _resize(self, image, tokens):
        if len(tokens) != 5:
            return "ERR SYNTAX"
        width = parse_int(tokens[3])
        height = parse_int(tokens[4])
        if width is None or height is None:
            return "ERR TYPE"
        if not in_range(width, 1, MAX_DIM) or not in_range(height, 1, MAX_DIM):
            return "ERR RANGE"
        self.journal.record(image)
        image.width, image.height = width, height
        return self._finish(image, "RESIZE", width, height)

    def _rotate(self, image, tokens):
        if len(tokens) != 4:
            return "ERR SYNTAX"
        degrees = parse_int(tokens[3])
        if degrees is None:
            return "ERR TYPE"
        if degrees not in (0, 90, 180, 270):
            return "ERR STATE"
        self.journal.record(image)
        if degrees in (90, 270):
            image.width, image.height = image.height, image.width
        image.rotation = (image.rotation + degrees) % 360
        return self._finish(image, "ROTATE", degrees, 0)

    def _tone(self, image, tokens, operation):
        if len(tokens) != 4:
            return "ERR SYNTAX"
        delta = parse_int(tokens[3])
        if delta is None:
            return "ERR TYPE"
        if not in_range(delta, -100, 100):
            return "ERR RANGE"
        self.journal.record(image)
        if operation == "BRIGHT":
            image.bright = max(-100, min(100, image.bright + delta))
        else:
            image.contrast = max(-100, min(100, image.contrast + delta))
        return self._finish(image, operation, delta, 0)

    def _filter(self, image, tokens):
        if len(tokens) != 4:
            return "ERR SYNTAX"
        name = tokens[3].upper()
        if not valid_filter(name):
            return "ERR ARG"
        self.journal.record(image)
        image.filter_name = name
        return self._finish(image, "FILTER", FILTER_CODES[name], 0)

    def _text(self, image, tokens):
        if len(tokens) != 6:
            return "ERR SYNTAX"
        x = parse_int(tokens[3])
        y = parse_int(tokens[4])
        length = parse_int(tokens[5])
        if x is None or y is None or length is None:
            return "ERR TYPE"
        if not in_range(length, 1, 64):
            return "ERR RANGE"
        if not in_range(x, 0, image.width - 1) or not in_range(y, 0, image.height - 1):
            return "ERR STATE"
        if image.texts >= MAX_TEXT:
            return "ERR LIMIT"
        self.journal.record(image)
        image.texts += 1
        image.textlen += length
        return self._finish(image, "TEXT", x, length)

    def _shape(self, image, tokens):
        if len(tokens) != 5:
            return "ERR SYNTAX"
        kind = tokens[3].upper()
        size = parse_int(tokens[4])
        if size is None:
            return "ERR TYPE"
        if not valid_shape(kind):
            return "ERR ARG"
        if not in_range(size, 1, 512):
            return "ERR RANGE"
        if image.shapes >= MAX_SHAPES:
            return "ERR LIMIT"
        self.journal.record(image)
        image.shapes += 1
        image.area += size * size
        return self._finish(image, "SHAPE", size, size)

    def remove(self, tokens):
        if len(tokens) != 2:
            return "ERR SYNTAX"
        image_id = tokens[1]
        if not valid_id(image_id):
            return "ERR ID"
        image = self.registry.get(image_id)
        if image is None:
            return "ERR NOT_FOUND"
        if not image.active:
            return "ERR STATE"
        self.journal.record(image)
        image.active = False
        return "OK REMOVE id=%s rev=%d" % (image_id, image.revision)

    def undo(self, tokens):
        if len(tokens) not in (2, 3):
            return "ERR SYNTAX"
        image_id = tokens[1]
        if not valid_id(image_id):
            return "ERR ID"
        if not self.registry.contains(image_id):
            return "ERR NOT_FOUND"
        steps = 1 if len(tokens) == 2 else parse_int(tokens[2])
        if steps is None:
            return "ERR TYPE"
        if not in_range(steps, 1, 100):
            return "ERR RANGE"
        error = self.journal.rewind(self.registry, image_id, steps)
        if error is not None:
            return "ERR " + error
        image = self.registry.get(image_id)
        return "OK UNDO id=%s rev=%d steps=%d state=%s" % (
            image_id, image.revision, steps, state_name(image))
