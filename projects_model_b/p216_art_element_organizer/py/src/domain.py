"""Art-element entities, constants and construction invariants."""

from dataclasses import dataclass

from lexer import parse_int, valid_id, valid_kind, valid_text

KINDS = ("image", "icon", "shape", "layer")
MIN_WEIGHT = 0
MAX_WEIGHT = 1000
MAX_ID_LEN = 12
OUTLIER_BAND = 200


@dataclass
class ArtElement:
    """One catalogued graphical asset."""

    ident: str
    name: str
    kind: str
    tag: str
    weight: int

    def clone(self, **changes):
        """Return a copy with selected fields replaced."""
        values = {
            "ident": self.ident,
            "name": self.name,
            "kind": self.kind,
            "tag": self.tag,
            "weight": self.weight,
        }
        values.update(changes)
        return ArtElement(**values)


def build_element(fields):
    """Validate a complete REGISTER field map and build an entity."""
    required = ("id", "name", "kind", "tag", "weight")
    for key in required:
        if key not in fields:
            return None, "ERR ARG"
        if len(fields) != len(required):
            return None, "ERR ARG"
    ident = fields["id"]
    name = fields["name"]
    kind = fields["kind"]
    tag = fields["tag"]
    if not valid_id(ident) or not valid_text(name) or not valid_text(tag):
        return None, "ERR ARG"
    if not valid_kind(kind):
        return None, "ERR ARG"
    weight, error = parse_int(fields["weight"], MIN_WEIGHT, MAX_WEIGHT)
    if error is not None:
        return None, error
    return ArtElement(ident, name, kind, tag, weight), None


def validate_patch(patch):
    """Validate decoded UPDATE values, leaving the id selector aside."""
    if not patch:
        return "ERR ARG"
    if "name" in patch and not valid_text(patch["name"]):
        return "ERR ARG"
    if "tag" in patch and not valid_text(patch["tag"]):
        return "ERR ARG"
    if "kind" in patch and not valid_kind(patch["kind"]):
        return "ERR ARG"
    if "weight" in patch:
        value, error = parse_int(patch["weight"], MIN_WEIGHT, MAX_WEIGHT)
        if error is not None:
            return error
        patch["weight"] = value
    return None
