"""State transitions for creation, allocation, equipment and leveling."""

from parser import parse_create, is_word, is_int, to_int, in_range, ATTRS
from store import Character


def cmd_init(store, hist, args, out):
    """Establish a fresh world with a validated attribute point budget."""
    if len(args) != 1 or not is_int(args[0]):
        out.append("ERR INIT")
        return False
    budget = to_int(args[0])
    if not in_range(budget, 1, 100000):
        out.append("ERR INIT")
        return False
    store.reset(budget)
    hist.clear()
    out.append("OK INIT " + str(budget))
    return True


def cmd_create(store, hist, args, out):
    """Create a character when the identifier is unique and inputs valid."""
    parsed = parse_create(args)
    if parsed is None:
        out.append("ERR ARGS")
        return False
    cid, name, race, klass = parsed
    if store.lookup(cid) is not None:
        out.append("ERR DUPLICATE")
        return False
    ch = Character(cid, name, race, klass)
    store.add(ch)
    hist.push(("CREATE", cid, None))
    out.append("OK CREATE " + cid)
    return True


def cmd_set(store, hist, args, out):
    """Mutate one attribute, recording the previous value for undo."""
    if len(args) != 3:
        out.append("ERR ARGS")
        return False
    cid, attr, raw = args[0], args[1], args[2]
    if not is_word(cid, 16):
        out.append("ERR ARGS")
        return False
    if attr not in ATTRS:
        out.append("ERR VALUE")
        return False
    if not is_int(raw):
        out.append("ERR VALUE")
        return False
    value = to_int(raw)
    if not in_range(value, 1, 999):
        out.append("ERR VALUE")
        return False
    ch = store.lookup(cid)
    if ch is None:
        out.append("ERR NOTFOUND")
        return False
    prev = getattr(ch, attr)
    if prev == value:
        out.append("OK SET " + cid + " " + attr + " " + str(value))
        return True
    setattr(ch, attr, value)
    hist.push(("SET", cid, (attr, prev)))
    out.append("OK SET " + cid + " " + attr + " " + str(value))
    return True


def cmd_equip(store, hist, args, out):
    """Attach an item to a character respecting capacity and uniqueness."""
    if len(args) != 2:
        out.append("ERR ARGS")
        return False
    cid, item = args[0], args[1]
    if not is_word(cid, 16) or not is_word(item, 12):
        out.append("ERR ARGS")
        return False
    ch = store.lookup(cid)
    if ch is None:
        out.append("ERR NOTFOUND")
        return False
    if len(ch.equipped) >= 4:
        out.append("ERR FULL")
        return False
    for existing in ch.equipped:
        if existing == item:
            out.append("ERR DUPLICATE")
            return False
    ch.equipped.append(item)
    hist.push(("EQUIP", cid, item))
    out.append("OK EQUIP " + cid + " " + item)
    return True


def cmd_levelup(store, hist, args, out):
    """Spend pool points to raise levels atomically or not at all."""
    if len(args) != 2:
        out.append("ERR ARGS")
        return False
    cid, raw = args[0], args[1]
    if not is_word(cid, 16) or not is_int(raw):
        out.append("ERR ARGS")
        return False
    n = to_int(raw)
    if not in_range(n, 1, 20):
        out.append("ERR RANGE")
        return False
    ch = store.lookup(cid)
    if ch is None:
        out.append("ERR NOTFOUND")
        return False
    cost = n * 3
    if cost > store.points:
        out.append("ERR POINTS")
        return False
    ch.level = ch.level + n
    store.points = store.points - cost
    hist.push(("LEVELUP", cid, n))
    out.append("OK LEVELUP " + cid + " " + str(ch.level) + " " + str(store.points))
    return True


def cmd_del(store, hist, args, out):
    """Delete a character while keeping a positional snapshot for undo."""
    if len(args) != 1:
        out.append("ERR ARGS")
        return False
    cid = args[0]
    if not is_word(cid, 16):
        out.append("ERR ARGS")
        return False
    ch = store.lookup(cid)
    if ch is None:
        out.append("ERR NOTFOUND")
        return False
    pos = store.index.get(cid)
    if pos is None:
        out.append("ERR NOTFOUND")
        return False
    snap = ch.snapshot()
    store.remove(cid)
    hist.push(("DEL", cid, (pos, snap)))
    out.append("OK DEL " + cid)
    return True
