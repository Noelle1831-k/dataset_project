"""Domain entities, invariants and the deterministic pixel pipeline."""

PARAM_KEYS = ("brightness", "contrast", "saturation")
EFFECTS = ("NONE", "BLUR", "SHARPEN")
EFFECT_ADJ = {"NONE": 0, "BLUR": -400, "SHARPEN": 600}
EFFECT_GAIN = {"NONE": 100, "BLUR": 85, "SHARPEN": 120}
SCORE_MIN = 0
SCORE_MAX = 10000
CHANNEL_MIN = 0
CHANNEL_MAX = 255
PARAM_MIN = -100
PARAM_MAX = 100


def idiv(value, divisor):
    """Truncating integer division toward zero, sign handled explicitly."""
    if value >= 0:
        return value // divisor
    return -((-value) // divisor)


def clamp(value, low, high):
    """Clamp an integer into an inclusive band."""
    if value < low:
        return low
    if value > high:
        return high
    return value


def score_of(preset):
    """Basis-point quality score from the current parameters."""
    total = 5000
    total += preset["brightness"] * 20
    total += preset["contrast"] * 15
    total += preset["saturation"] * 12
    total += EFFECT_ADJ.get(preset["effect"], 0)
    return clamp(total, SCORE_MIN, SCORE_MAX)


def build_preset(preset_id, name):
    """Construct a preset record with neutral defaults."""
    return {
        "id": preset_id,
        "name": name,
        "brightness": 0,
        "contrast": 0,
        "saturation": 0,
        "effect": "NONE",
        "applies": 0,
        "seq": 0,
    }


def valid_param(key):
    """True when the key addresses a signed numeric parameter."""
    return key in PARAM_KEYS


def is_valid_effect(effect):
    """True when the effect token is part of the closed enum."""
    return effect in EFFECTS


def transform_pixel(preset, px):
    """Apply brightness, contrast, saturation and effect as integer stages."""
    stage = idiv(px * (100 + preset["brightness"]), 100)
    stage = clamp(stage, CHANNEL_MIN, CHANNEL_MAX)
    stage = 128 + idiv((stage - 128) * (100 + preset["contrast"]), 100)
    stage = clamp(stage, CHANNEL_MIN, CHANNEL_MAX)
    stage = 128 + idiv((stage - 128) * (100 + preset["saturation"]), 100)
    stage = clamp(stage, CHANNEL_MIN, CHANNEL_MAX)
    gain = EFFECT_GAIN.get(preset["effect"], 100)
    stage = 128 + idiv((stage - 128) * gain, 100)
    return clamp(stage, CHANNEL_MIN, CHANNEL_MAX)


def check_invariants(preset):
    """Return None when the record satisfies every domain invariant."""
    if preset["id"] == "":
        return "BAD_VALUE"
    for key in PARAM_KEYS:
        if preset[key] < PARAM_MIN or preset[key] > PARAM_MAX:
            return "RANGE"
    if not is_valid_effect(preset["effect"]):
        return "BAD_VALUE"
    if preset["applies"] < 0:
        return "RANGE"
    return None
