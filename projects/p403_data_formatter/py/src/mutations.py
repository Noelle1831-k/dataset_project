"""State transitions for add, update, delete, and batch formatting."""

try:
    from . import parser
except ImportError:
    import parser


def read_fields(args):
    if len(args) != 5:
        return "ERR ARGS", None
    rid = parser.parse_id(args[0])
    name = args[1]
    score = parser.parse_score(args[2])
    city = args[3]
    active = parser.parse_active(args[4])
    if rid is None or score is None or active is None:
        return "ERR VALUE", None
    if not parser.is_word(name) or not parser.is_word(city):
        return "ERR VALUE", None
    return None, {"id": rid, "name": name, "score": score, "city": city, "active": active}


def add_record(store, history, args):
    error, record = read_fields(args)
    if error:
        return error
    if store.get(record["id"]) is not None:
        return "ERR DUP"
    history.record(store)
    store.add(record)
    return "OK ADD %d" % record["id"]


def update_record(store, history, args):
    error, record = read_fields(args)
    if error:
        return error
    if store.get(record["id"]) is None:
        return "ERR NOTFOUND"
    history.record(store)
    store.add(record)
    return "OK UPDATE %d" % record["id"]


def delete_record(store, history, args):
    if len(args) != 1:
        return "ERR ARGS"
    rid = parser.parse_id(args[0])
    if rid is None:
        return "ERR VALUE"
    if store.get(rid) is None:
        return "ERR NOTFOUND"
    history.record(store)
    store.remove(rid)
    return "OK DELETE %d" % rid


def upper_word(text):
    out = []
    for ch in text:
        if "a" <= ch <= "z":
            out.append(chr(ord(ch) - 32))
        else:
            out.append(ch)
    return "".join(out)


def format_data(store, history, args):
    if len(args) < 1:
        return "ERR ARGS"
    rule = args[0]
    if rule == "DEDUP":
        if len(args) != 2 or args[1] not in ("name", "city"):
            return "ERR VALUE"
        key = args[1]
        history.record(store)
        seen = set()
        removed = 0
        for rid in store.ids():
            value = store.get(rid)[key]
            if value in seen:
                store.remove(rid)
                removed += 1
            else:
                seen.add(value)
        return "OK FORMAT %d" % removed
    if rule == "SCALE":
        if len(args) != 3 or args[1] != "score":
            return "ERR VALUE"
        pct = parser.parse_pct(args[2])
        if pct is None:
            return "ERR VALUE"
        history.record(store)
        changed = 0
        for rid in store.ids():
            record = store.get(rid)
            value = (record["score"] * pct) // 100
            if value > 1000:
                value = 1000
            if value != record["score"]:
                record["score"] = value
                changed += 1
        return "OK FORMAT %d" % changed
    if rule == "UPPER":
        if len(args) != 2 or args[1] not in ("name", "city"):
            return "ERR VALUE"
        key = args[1]
        history.record(store)
        changed = 0
        for rid in store.ids():
            record = store.get(rid)
            value = upper_word(record[key])
            if value != record[key]:
                record[key] = value
                changed += 1
        return "OK FORMAT %d" % changed
    return "ERR VALUE"
