"""Texture domain entity, mode constants and field invariant checks."""

from lexer import BOUNDS, decode_int, decode_mode

BLENDS = ("NORMAL", "ADD", "MULTIPLY", "OVERLAY")
TILINGS = ("CLAMP", "SEAMLESS")
INT_FIELDS = ("seed", "scale", "octaves", "contrast")

DEFAULTS = {
    "seed": 0,
    "scale": 4,
    "octaves": 3,
    "contrast": 50,
    "blend": "NORMAL",
    "tiling": "CLAMP",
}


class Texture:
    """One procedural texture layer definition."""

    __slots__ = ("tid", "seed", "scale", "octaves", "contrast", "blend", "tiling")

    def __init__(self, tid, seed, scale, octaves, contrast, blend, tiling):
        self.tid = tid
        self.seed = seed
        self.scale = scale
        self.octaves = octaves
        self.contrast = contrast
        self.blend = blend
        self.tiling = tiling

    def clone(self):
        """Detached copy used inside journal snapshots."""
        return Texture(self.tid, self.seed, self.scale, self.octaves,
                       self.contrast, self.blend, self.tiling)

    def value_of(self, name):
        """Field accessor for the generic filter/leaderboard sort keys."""
        return getattr(self, name)

    def render_key(self):
        """Compact single-line identity used by list-style output."""
        return "id=%s blend=%s tiling=%s scale=%d octaves=%d contrast=%d seed=%d" % (
            self.tid, self.blend, self.tiling, self.scale,
            self.octaves, self.contrast, self.seed)


def decode_field(name, raw):
    """Typed decode for an integer field or a mode field."""
    if name in INT_FIELDS:
        return decode_int(name, raw)
    return decode_mode(name, raw)


def build_texture(tid, fields):
    """Assemble a texture from raw key/value strings using declared defaults."""
    state = dict(DEFAULTS)
    state["seed"] = DEFAULTS["seed"]
    for key in ("seed", "scale", "octaves", "contrast", "blend", "tiling"):
        if key not in fields:
            continue
        value, err = decode_field(key, fields[key])
        if err is not None:
            return None, err
        state[key] = value
    tex = Texture(tid, state["seed"], state["scale"], state["octaves"],
                  state["contrast"], state["blend"], state["tiling"])
    return tex, check_invariants(tex)


def apply_fields(tex, fields):
    """Return an updated clone, leaving the original untouched on error."""
    clone = tex.clone()
    for key in ("seed", "scale", "octaves", "contrast", "blend", "tiling"):
        if key not in fields:
            continue
        value, err = decode_field(key, fields[key])
        if err is not None:
            return None, err
        setattr(clone, key, value)
    return clone, check_invariants(clone)


def check_invariants(tex):
    """Final semantic guard over ranges, modes and identifier shape."""
    if not (1 <= len(tex.tid) <= 24):
        return "ARG"
    for name in INT_FIELDS:
        lo, hi = BOUNDS[name]
        value = tex.value_of(name)
        if value is None or not (lo <= value <= hi):
            return "BOUNDS"
    if tex.blend not in BLENDS or tex.tiling not in TILINGS:
        return "ARG"
    return None
