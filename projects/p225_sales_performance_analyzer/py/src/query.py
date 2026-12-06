"""Record lookup, filtered scans and output shaping for REC lines."""

from parser import AMOUNT_MAX, expect_argc, expect_range, fail, parse_int, parse_id, parse_region


def format_record(rec):
    parts = ["REC", str(rec["id"]), rec["rep"], rec["region"],
             str(rec["amount"]), str(rec["units"])]
    return " ".join(parts)


def get_one(store, tokens):
    expect_argc(tokens, 2)
    rid = parse_id(tokens[1])
    rec = store.require(rid)
    return [format_record(rec)]


def matches(rec, region, low, high):
    if region is not None and rec["region"] != region:
        return False
    if low is not None and rec["amount"] < low:
        return False
    if high is not None and rec["amount"] > high:
        return False
    return True


def parse_filter(tokens):
    n = expect_range(tokens, 1, 4)
    region = None
    low = None
    high = None
    if n >= 2:
        region = parse_region(tokens[1])
    if n == 3:
        fail("SYNTAX")
    if n == 4:
        low = parse_int(tokens[2], 0, AMOUNT_MAX)
        high = parse_int(tokens[3], 0, AMOUNT_MAX)
        if low > high:
            fail("RANGE")
    return region, low, high


def list_records(store, tokens):
    region, low, high = parse_filter(tokens)
    ids = store.ids_sorted()
    body = []
    scanned = 0
    for rid in ids:
        rec = store.records[rid]
        scanned += 1
        if not matches(rec, region, low, high):
            continue
        body.append(format_record(rec))
    header = "LIST " + str(len(body))
    return [header] + body
