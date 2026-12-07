"""State transitions for SET / DEL / CALC / CONV with invariant checks."""

from parser import is_name, parse_int, trunc_div, op_code, LIMIT, MAX_POW
from query import resolve_operand


UNITS = {
    "mm": ("LEN", 1), "cm": ("LEN", 10), "m": ("LEN", 1000),
    "km": ("LEN", 1000000), "in": ("LEN", 254), "ft": ("LEN", 3048),
    "mg": ("MAS", 1), "g": ("MAS", 1000), "kg": ("MAS", 1000000),
    "lb": ("MAS", 453592), "oz": ("MAS", 28350),
    "ms": ("TIM", 1), "s": ("TIM", 1000), "min": ("TIM", 60000),
    "h": ("TIM", 3600000),
}


def cmd_set(store, hist, args):
    if len(args) != 2:
        return ["ERR ARG SET"]
    name = args[0]
    if not is_name(name):
        return ["ERR NAME " + name]
    ok, value = parse_int(args[1])
    if not ok:
        return ["ERR NUM " + args[1]]
    hist.record("SET", name, store.has(name), store.get(name))
    store.put(name, value)
    hist.annotate("SET " + name + " " + str(value))
    return ["OK SET " + name + " " + str(value)]

def cmd_del(store, hist, args):
    if len(args) != 1:
        return ["ERR ARG DEL"]
    name = args[0]
    if not is_name(name):
        return ["ERR NAME " + name]
    if not store.has(name):
        return ["ERR NOENT " + name]
    old = store.get(name)
    hist.record("DEL", name, True, old)
    hist.annotate("DEL " + name + " " + str(old))
    store.remove(name)
    return ["OK DEL " + name]


def apply_op(op, a, b):
    """Return (value, error_code) for one integer operator."""
    if op == "ADD":
        value = a + b
    elif op == "SUB":
        value = a - b
    elif op == "MUL":
        value = a * b
    elif op == "DIV":
        if b == 0:
            return (0, "DIVZERO")
        return (trunc_div(a, b), "")
    elif op == "MOD":
        if b == 0:
            return (0, "DIVZERO")
        return (a - trunc_div(a, b) * b, "")
    elif op == "POW":
        if b < 0 or b > MAX_POW:
            return (0, "RANGE")
        value = 1
        step = 0
        while step < b:
            value *= a
            if value > LIMIT or value < -LIMIT:
                return (0, "RANGE")
            step += 1
    elif op == "PCT":
        value = trunc_div(a * b, 100)
    else:
        return (0, "BADARG")
    if value > LIMIT or value < -LIMIT:
        return (0, "RANGE")
    return (value, "")


def cmd_calc(store, hist, args):
    if len(args) != 4:
        return ["ERR ARG CALC"]
    name, op_tok, left, right = args[0], args[1], args[2], args[3]
    if not is_name(name):
        return ["ERR NAME " + name]
    op = op_code(op_tok)
    if op is None:
        return ["ERR BADARG " + op_tok]
    for tok in (left, right):
        status, _ = resolve_operand(store, tok)
        if status != "OK":
            return ["ERR " + status + " " + tok]
    a = resolve_operand(store, left)[1]
    b = resolve_operand(store, right)[1]
    value, err = apply_op(op, a, b)
    if err != "":
        return ["ERR " + err]
    hist.record("CALC", name, store.has(name), store.get(name))
    hist.annotate("CALC " + name + " " + op + " " + left + " " + right + " " + str(value))
    store.put(name, value)
    return ["OK CALC " + name + " " + str(value)]


def cmd_conv(store, hist, args):
    if len(args) != 4:
        return ["ERR ARG CONV"]
    name = args[0]
    src = args[1]
    dst = args[2]
    if not is_name(name):
        return ["ERR NAME " + name]
    if src not in UNITS:
        return ["ERR UNIT " + src]
    if dst not in UNITS:
        return ["ERR UNIT " + dst]
    src_dim, src_factor = UNITS[src]
    dst_dim, dst_factor = UNITS[dst]
    if src_dim != dst_dim:
        return ["ERR DIM " + src + " " + dst]
    ok, value = parse_int(args[3])
    if not ok:
        return ["ERR NUM " + args[3]]
    scaled = value * src_factor
    result = trunc_div(scaled, dst_factor)
    if result > LIMIT or result < -LIMIT:
        return ["ERR RANGE"]
    hist.record("CONV", name, store.has(name), store.get(name))
    hist.annotate("CONV " + name + " " + src + " " + dst + " " + str(value) + " " + str(result))
    store.put(name, result)
    return ["OK CONV " + name + " " + str(result)]
