"""Listing with deterministic ordering and limit truncation."""

from parser import parse_int, parse_order, parse_sort
from ranking import log_score

SORT_DATE = 0
SORT_DUR = 1
SORT_QUALITY = 2
SORT_SCORE = 3


def err(code):
    print("ERR " + code)


def sort_key(user, log, key):
    if key == SORT_DATE:
        return log.date
    if key == SORT_DUR:
        return log.duration()
    if key == SORT_QUALITY:
        return log.quality
    return log_score(user, log)


def ordered_logs(user, key, descending):
    ordered = sorted(user.logs, key=lambda item: item.lid)
    ordered.sort(key=lambda item: sort_key(user, item, key), reverse=descending)
    return ordered


def handle_list(world, toks):
    if len(toks) != 5:
        return err("SYNTAX")
    user = world.find_user(toks[1])
    if user is None:
        return err("NOENT")
    key = parse_sort(toks[2])
    order = parse_order(toks[3])
    if key is None or order is None:
        return err("ARGS")
    limit = parse_int(toks[4])
    if limit is None:
        return err("SYNTAX")
    if limit < 1 or limit > 1000:
        return err("DOMAIN")
    rows = ordered_logs(user, key, order == 1)
    shown = 0
    while shown < len(rows) and shown < limit:
        log = rows[shown]
        print("ROW %d %s %d %d %d" % (log.lid, log.date, log.duration(),
                                      log.quality, log_score(user, log)))
        shown += 1
    print("END %d" % shown)
    return None
