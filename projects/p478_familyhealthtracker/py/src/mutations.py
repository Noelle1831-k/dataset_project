"""State-changing commands and domain validation."""

import parser
import store as data
import history

KIND_RANGES = {"W": (200, 3000), "H": (50, 250), "SYS": (60, 260), "DIA": (30, 160)}
EVENT_TYPES = ("M", "R", "X")


def kind_valid(kind):
    return kind in KIND_RANGES


def value_in_range(kind, value):
    low, high = KIND_RANGES[kind]
    return low <= value <= high


def member_add(st, args):
    if len(args) != 5:
        return "ERR E_ARGS"
    mid, name, age_text = args[2], args[3], args[4]
    if not parser.is_member_id(mid):
        return "ERR E_ID"
    if not parser.is_person_name(name):
        return "ERR E_NAME"
    age = parser.parse_int(age_text)
    if age is None:
        return "ERR E_ARGS"
    if age < 0 or age > 120:
        return "ERR E_AGE"
    if data.find_member(st, mid) is not None:
        return "ERR E_DUP"
    if data.member_count(st) >= data.MEMBER_LIMIT:
        return "ERR E_FULL"
    st["members"][mid] = {"id": mid, "name": name, "age": age}
    history.push_history(st, {"type": "M_ADD", "mid": mid})
    return "OK MEMBER " + mid


def member_set(st, args):
    if len(args) != 5:
        return "ERR E_ARGS"
    mid, name, age_text = args[2], args[3], args[4]
    if not parser.is_member_id(mid):
        return "ERR E_ID"
    if not parser.is_person_name(name):
        return "ERR E_NAME"
    age = parser.parse_int(age_text)
    if age is None:
        return "ERR E_ARGS"
    if age < 0 or age > 120:
        return "ERR E_AGE"
    current = data.find_member(st, mid)
    if current is None:
        return "ERR E_NOENT"
    history.push_history(st, {
        "type": "M_SET", "mid": mid,
        "old_name": current["name"], "old_age": current["age"],
    })
    current["name"] = name
    current["age"] = age
    return "OK MEMBER " + mid


def member_del(st, args):
    if len(args) != 3:
        return "ERR E_ARGS"
    mid = args[2]
    if not parser.is_member_id(mid):
        return "ERR E_ID"
    current = data.find_member(st, mid)
    if current is None:
        return "ERR E_NOENT"
    if data.member_has_data(st, mid):
        return "ERR E_NOTEMPTY"
    history.push_history(st, {
        "type": "M_DEL", "mid": mid,
        "name": current["name"], "age": current["age"],
    })
    del st["members"][mid]
    return "OK MEMBER " + mid


def vital_add(st, args):
    if len(args) != 4:
        return "ERR E_ARGS"
    mid, kind, value_text = args[1], args[2], args[3]
    if not parser.is_member_id(mid):
        return "ERR E_ID"
    if data.find_member(st, mid) is None:
        return "ERR E_NOENT"
    if not kind_valid(kind):
        return "ERR E_KIND"
    value = parser.parse_int(value_text)
    if value is None:
        return "ERR E_ARGS"
    if not value_in_range(kind, value):
        return "ERR E_VALUE"
    if data.vital_count(st) >= data.VITAL_LIMIT:
        return "ERR E_FULL"
    seq = data.next_sequence(st)
    st["vitals"].append({"mid": mid, "kind": kind, "value": value, "seq": seq})
    history.push_history(st, {"type": "V_ADD", "seq": seq})
    return "OK VITAL " + mid + " " + kind + " " + str(value)


def goal_set(st, args):
    if len(args) != 5:
        return "ERR E_ARGS"
    mid, kind, target_text, day_text = args[1], args[2], args[3], args[4]
    if not parser.is_member_id(mid):
        return "ERR E_ID"
    if data.find_member(st, mid) is None:
        return "ERR E_NOENT"
    if not kind_valid(kind):
        return "ERR E_KIND"
    target = parser.parse_int(target_text)
    deadline = parser.parse_int(day_text)
    if target is None or deadline is None:
        return "ERR E_ARGS"
    if not value_in_range(kind, target):
        return "ERR E_VALUE"
    if deadline < 0 or deadline > 1000:
        return "ERR E_DAY"
    old = data.find_goal(st, mid, kind)
    if old is None and data.goal_count(st) >= data.GOAL_LIMIT:
        return "ERR E_FULL"
    entry = {"type": "G_SET", "mid": mid, "kind": kind, "had_old": old is not None,
             "old_target": 0, "old_deadline": 0}
    if old is not None:
        entry["old_target"] = old["target"]
        entry["old_deadline"] = old["deadline"]
    history.push_history(st, entry)
    st["goals"][data.goal_key(mid, kind)] = {
        "mid": mid, "kind": kind, "target": target, "deadline": deadline,
    }
    return "OK GOAL " + mid + " " + kind


def event_add(st, args):
    if len(args) != 6:
        return "ERR E_ARGS"
    eid, mid, day_text, etype, duration_text = args[1:6]
    if not parser.is_event_id(eid):
        return "ERR E_ID"
    if not parser.is_member_id(mid):
        return "ERR E_ID"
    day = parser.parse_int(day_text)
    duration = parser.parse_int(duration_text)
    if day is None or duration is None:
        return "ERR E_ARGS"
    if data.find_member(st, mid) is None:
        return "ERR E_NOENT"
    if day < 0 or day > 1000:
        return "ERR E_DAY"
    if etype not in EVENT_TYPES:
        return "ERR E_TYPE"
    if duration < 5 or duration > 240:
        return "ERR E_VALUE"
    if data.find_event(st, eid) is not None:
        return "ERR E_DUP"
    if data.event_count(st) >= data.EVENT_LIMIT:
        return "ERR E_FULL"
    st["events"][eid] = {"eid": eid, "mid": mid, "day": day, "type": etype,
                         "duration": duration, "done": False, "done_day": -1}
    history.push_history(st, {"type": "E_ADD", "eid": eid})
    return "OK EVENT " + eid


def event_complete(st, args):
    if len(args) != 3:
        return "ERR E_ARGS"
    eid, day_text = args[1], args[2]
    if not parser.is_event_id(eid):
        return "ERR E_ID"
    day = parser.parse_int(day_text)
    if day is None:
        return "ERR E_ARGS"
    current = data.find_event(st, eid)
    if current is None:
        return "ERR E_NOENT"
    if current["done"]:
        return "ERR E_DONE"
    if day < 0 or day > 1000 or day < current["day"]:
        return "ERR E_DAY"
    history.push_history(st, {"type": "E_DONE", "eid": eid})
    current["done"] = True
    current["done_day"] = day
    return "OK DONE " + eid + " " + str(day)
