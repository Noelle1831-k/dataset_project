"""Create / update / delete state transitions with range invariants."""

from parser import FIELD_VALUES, parse_date, parse_int, parse_name, parse_chrono, parse_uid
from store import (Action, Log, MAX_LOGS, MAX_DURATION, MIN_DURATION,
                   copy_log, norm_duration, read_field, write_field)
from history import KIND_CREATE, KIND_DELETE, KIND_UPDATE, record

FIELD_DATE = 6


def err(code):
    print("ERR " + code)


def in_range(field, value):
    if field == 1 or field == 2:
        return 0 <= value <= 1439
    if field == 3:
        return 1 <= value <= 100
    if field == 4:
        return 0 <= value <= 600
    if field == 5:
        return 0 <= value <= 240
    return False


def handle_user(world, toks):
    if len(toks) != 5:
        return err("SYNTAX")
    uid = parse_uid(toks[1])
    if uid is None:
        return err("ARGS")
    name = parse_name(toks[2])
    if name is None:
        return err("ARGS")
    target = parse_int(toks[3])
    if target is None:
        return err("SYNTAX")
    if target < 240 or target > 600:
        return err("DOMAIN")
    chrono = parse_chrono(toks[4])
    if chrono is None:
        return err("ARGS")
    if world.find_user(uid) is not None:
        return err("EXISTS")
    world.register(uid, name, target, chrono)
    print("OK USER " + uid)


def handle_log(world, toks):
    if len(toks) != 9:
        return err("SYNTAX")
    user = world.find_user(toks[1])
    if user is None:
        return err("NOENT")
    lid = parse_int(toks[2])
    if lid is None:
        return err("SYNTAX")
    if lid < 1 or lid > 99999:
        return err("DOMAIN")
    date = parse_date(toks[3])
    if date is None:
        return err("ARGS")
    nums = [parse_int(toks[i]) for i in range(4, 9)]
    if any(value is None for value in nums):
        return err("SYNTAX")
    bed, wake, quality, caffeine, exercise = nums
    dur = norm_duration(bed, wake)
    valid = 0 <= bed <= 1439 and 0 <= wake <= 1439
    valid = valid and MIN_DURATION <= dur <= MAX_DURATION
    valid = valid and 1 <= quality <= 100
    valid = valid and 0 <= caffeine <= 600
    valid = valid and 0 <= exercise <= 240
    if not valid:
        return err("DOMAIN")
    if user.find_log(lid) is not None:
        return err("EXISTS")
    if len(user.logs) >= MAX_LOGS:
        return err("FULL")
    user.logs.append(Log(lid, date, bed, wake, quality, caffeine, exercise))
    record(user, Action(KIND_CREATE, lid))
    print("OK LOG " + user.uid + " " + str(lid))


def handle_upd(world, toks):
    if len(toks) != 5:
        return err("SYNTAX")
    user = world.find_user(toks[1])
    if user is None:
        return err("NOENT")
    lid = parse_int(toks[2])
    if lid is None:
        return err("SYNTAX")
    field = FIELD_VALUES.get(toks[3])
    if field is None:
        return err("ARGS")
    log = user.find_log(lid)
    if log is None:
        return err("NOENT")
    snap = copy_log(log)
    if field == FIELD_DATE:
        date = parse_date(toks[4])
        if date is None:
            return err("ARGS")
        log.date = date
    else:
        value = parse_int(toks[4])
        if value is None:
            return err("SYNTAX")
        if not in_range(field, value):
            return err("DOMAIN")
        old = read_field(log, field)
        write_field(log, field, value)
        if field in (1, 2) and not MIN_DURATION <= log.duration() <= MAX_DURATION:
            write_field(log, field, old)
            return err("DOMAIN")
    record(user, Action(KIND_UPDATE, lid, field, snap))
    print("OK UPD " + user.uid + " " + str(lid))


def handle_del(world, toks):
    if len(toks) != 3:
        return err("SYNTAX")
    user = world.find_user(toks[1])
    if user is None:
        return err("NOENT")
    lid = parse_int(toks[2])
    if lid is None:
        return err("SYNTAX")
    index = user.index_of(lid)
    if index < 0:
        return err("NOENT")
    snap = copy_log(user.logs[index])
    del user.logs[index]
    record(user, Action(KIND_DELETE, lid, 0, snap))
    print("OK DEL " + user.uid + " " + str(lid))
