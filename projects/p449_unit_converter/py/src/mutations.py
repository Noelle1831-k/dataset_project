"""State transitions: define, remove and the affine conversion kernel."""

from parser import FACTOR_MAX, FACTOR_MIN, OFFSET_ABS, VALUE_MAX


def check_unit_args(factor, offset):
    if factor is None or offset is None:
        return "ERR ARG"
    if factor < FACTOR_MIN or factor > FACTOR_MAX:
        return "ERR RANGE"
    if offset < -OFFSET_ABS or offset > OFFSET_ABS:
        return "ERR RANGE"
    return None


def define_unit(store, name, dim, factor, offset):
    bad = check_unit_args(factor, offset)
    if bad is not None:
        return bad
    if store.exists(name):
        return "ERR DUPLICATE"
    store.insert(name, dim, factor, offset, False)
    return "OK DEFINED " + name


def remove_unit(store, name):
    if not store.exists(name):
        return "ERR UNKNOWN_UNIT"
    if store.is_builtin(name):
        return "ERR BUILTIN"
    store.delete(name)
    return "OK REMOVED " + name


def shift(value, offset):
    total = value + offset
    return total


def scaled_div(num, den):
    """Floor division with explicit sign handling so every port agrees."""
    if den <= 0:
        return None
    if num >= 0:
        return num // den
    return -((-num) // den)


def convert_value(store, value, src, dst):
    if value is None:
        return None, "ERR ARG"
    if value > VALUE_MAX or value < -VALUE_MAX:
        return None, "ERR RANGE"
    a = store.get(src)
    b = store.get(dst)
    if a is None or b is None:
        return None, "ERR UNKNOWN_UNIT"
    if a["dim"] != b["dim"]:
        return None, "ERR DIM_MISMATCH"
    base = a["factor"] * value + a["offset"]
    delta = base - b["offset"]
    out = scaled_div(delta, b["factor"])
    if out is None:
        return None, "ERR RANGE"
    return out, None


def batch_values(store, src, dst, values):
    if len(values) == 0:
        return None, "ERR EMPTY_BATCH"
    results = []
    for value in values:
        out, err = convert_value(store, value, src, dst)
        if err is not None:
            return None, err
        results.append(out)
    return results, None
