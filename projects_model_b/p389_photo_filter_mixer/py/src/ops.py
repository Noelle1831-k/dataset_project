"""Stateful command operations and their validation policies."""

from domain import Filter, Image, Layer, layer_effect, compose_color, luma_of
from journal import JournalLog
from lexer import decode_range, expect_count, valid_category, valid_id
from metrics import summarize, render_mix_line
from registry import Repository
import search as search_mod


class OperationEngine:
    """Coordinates repository reads, mutations, and the undo journal."""

    def __init__(self):
        self.repository = Repository()
        self.journal = JournalLog(self.repository)

    def define(self, tokens):
        """Create or replace a reusable filter preset."""
        if not expect_count(tokens, 7):
            return ["ERR ARG"]
        filter_id = tokens[1]
        if not valid_id(filter_id):
            return ["ERR ARG"]
        category = tokens[2]
        if not valid_category(category):
            return ["ERR CATEGORY"]
        strength = decode_range(tokens[3], 0, 10000)
        if not strength.ok:
            return ["ERR RANGE"]
        shifts = [decode_range(token, -255, 255) for token in tokens[4:7]]
        if not all(item.ok for item in shifts):
            return ["ERR RANGE"]
        value = Filter(filter_id, category, strength.value,
                      shifts[0].value, shifts[1].value, shifts[2].value)
        updated = self.repository.get_filter(filter_id) is not None
        if not self.journal.record_filter(filter_id):
            return ["ERR HISTORY"]
        self.repository.put_filter(value)
        delta = ",".join(str(shift.value) for shift in shifts)
        return [f"OK DEFINE {filter_id} category={category} "
                f"strength={strength.value} delta={delta} updated={1 if updated else 0}"]

    def load(self, tokens):
        """Register a fresh base image."""
        if not expect_count(tokens, 7):
            return ["ERR ARG"]
        image_id = tokens[1]
        if not valid_id(image_id):
            return ["ERR ARG"]
        values = [decode_range(tokens[2], 1, 4096),
                  decode_range(tokens[3], 1, 4096)]
        values += [decode_range(token, 0, 255) for token in tokens[4:7]]
        if not all(item.ok for item in values):
            return ["ERR RANGE"]
        if self.repository.get_image(image_id) is not None:
            return ["ERR EXISTS"]
        width, height, red, green, blue = [item.value for item in values]
        if not self.journal.record_image(image_id):
            return ["ERR HISTORY"]
        self.repository.put_image(Image(image_id, width, height, red, green, blue))
        return [f"OK LOAD {image_id} size={width}x{height} base={red},{green},{blue}"]

    def apply(self, tokens):
        """Append one filter layer to an existing image."""
        if not expect_count(tokens, 4):
            return ["ERR ARG"]
        image_id, filter_id = tokens[1], tokens[2]
        if not valid_id(image_id) or not valid_id(filter_id):
            return ["ERR ARG"]
        image = self.repository.get_image(image_id)
        if image is None:
            return ["ERR NOTFOUND"]
        preset = self.repository.get_filter(filter_id)
        if preset is None:
            return ["ERR NOTFOUND"]
        mix = decode_range(tokens[3], 1, 10000)
        if not mix.ok:
            return ["ERR RANGE"]
        if len(image.layers) >= 16:
            return ["ERR FULL"]
        if not self.journal.record_image(image_id):
            return ["ERR HISTORY"]
        image.layers.append(Layer(filter_id, mix.value))
        image.revision += 1
        return [f"OK APPLY {image_id} slot={len(image.layers)} filter={filter_id} mix={mix.value}"]

    def adjust(self, tokens):
        """Change a layer's mix, or remove it when the mix is zero."""
        if not expect_count(tokens, 4):
            return ["ERR ARG"]
        image_id = tokens[1]
        if not valid_id(image_id):
            return ["ERR ARG"]
        image = self.repository.get_image(image_id)
        if image is None:
            return ["ERR NOTFOUND"]
        slot = decode_range(tokens[2], 1, 16)
        if not slot.ok or slot.value > len(image.layers):
            return ["ERR SLOT"]
        mix = decode_range(tokens[3], 0, 10000)
        if not mix.ok:
            return ["ERR RANGE"]
        if not self.journal.record_image(image_id):
            return ["ERR HISTORY"]
        if mix.value == 0:
            image.layers.pop(slot.value - 1)
            image.revision += 1
            return [f"OK ADJUST {image_id} slot={slot.value} removed=1"]
        image.layers[slot.value - 1].mix_bp = mix.value
        image.revision += 1
        return [f"OK ADJUST {image_id} slot={slot.value} mix={mix.value}"]

    def inspect(self, tokens):
        """Render base state, composed color, mix metrics, and layer effects."""
        if not expect_count(tokens, 2):
            return ["ERR ARG"]
        image_id = tokens[1]
        if not valid_id(image_id):
            return ["ERR ARG"]
        image = self.repository.get_image(image_id)
        if image is None:
            return ["ERR NOTFOUND"]
        color = compose_color(image, self.repository.filters)
        lines = [f"IMAGE {image_id} size={image.width}x{image.height} "
                 f"base={image.r},{image.g},{image.b} layers={len(image.layers)} "
                 f"revision={image.revision}",
                 f"RESULT rgb={color[0]},{color[1]},{color[2]} luma={luma_of(*color)}",
                 render_mix_line([layer.mix_bp for layer in image.layers])]
        for index, layer in enumerate(image.layers, 1):
            preset = self.repository.filters.get(layer.filter_id)
            if preset is None:
                continue
            effect = layer_effect(preset, layer.mix_bp)
            lines.append(f"LAYER slot={index} filter={layer.filter_id} "
                         f"mix={layer.mix_bp} effect={effect[0]},{effect[1]},{effect[2]}")
        return lines

    def search(self, tokens):
        """Filter the preset catalog with a strength threshold."""
        if not expect_count(tokens, 3):
            return ["ERR ARG"]
        category = tokens[1]
        if category != "ALL" and not valid_category(category):
            return ["ERR CATEGORY"]
        minimum = decode_range(tokens[2], 0, 10000)
        if not minimum.ok:
            return ["ERR RANGE"]
        return search_mod.search_presets(self.repository, category, minimum.value)

    def rollback(self, tokens):
        """Undo prior successful mutations in reverse order."""
        if not expect_count(tokens, 2):
            return ["ERR ARG"]
        steps = decode_range(tokens[1], 1, 1000000)
        if not steps.ok:
            return ["ERR RANGE"]
        undone = self.journal.rollback(steps.value)
        return [f"ROLLBACK undone={undone} remaining={self.journal.size()}"]
