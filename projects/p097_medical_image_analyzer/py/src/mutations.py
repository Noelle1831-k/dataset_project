"""Create/update/delete transitions with invariant enforcement and undo frames."""

from parser import (
    MODALITIES, FIELDS, AREA_MIN, AREA_MAX, BP_MIN, BP_MAX,
    COUNT_MIN, COUNT_MAX, AGE_MIN, AGE_MAX, clamp,
)
from store import Study, Lesion


def cmd_study(store, args):
    if len(args) != 4:
        return "ERR ARG"
    sid, modality, age_tok, region = args
    age = _int_or_none(age_tok)
    if age is None:
        return "ERR ARG"
    if modality not in MODALITIES:
        return "ERR SYNTAX"
    if age < AGE_MIN or age > AGE_MAX:
        return "ERR RANGE"
    if store.has_study(sid):
        return "ERR DUP_ID"
    store.add_study(Study(sid, modality, age, region))
    return "OK STUDY " + sid


def cmd_lesion(store, args):
    if len(args) != 6:
        return "ERR ARG"
    lid, sid = args[0], args[1]
    nums = [_int_or_none(t) for t in args[2:]]
    if any(n is None for n in nums):
        return "ERR ARG"
    area, contrast, margin, count = nums
    if not store.has_study(sid):
        return "ERR NO_STUDY"
    if store.has_lesion(lid):
        return "ERR DUP_ID"
    if area < AREA_MIN or area > AREA_MAX or count < COUNT_MIN or count > COUNT_MAX:
        return "ERR RANGE"
    if contrast < BP_MIN or contrast > BP_MAX or margin < BP_MIN or margin > BP_MAX:
        return "ERR RANGE"
    lesion = Lesion(lid, sid, area, contrast, margin, count)
    store.add_lesion(lesion)
    store.undo.append({"kind": "uncreate", "lid": lid})
    return "OK LESION " + lid


def cmd_measure(store, args):
    if len(args) != 3:
        return "ERR ARG"
    lid = args[0]
    da, dc = _int_or_none(args[1]), _int_or_none(args[2])
    if da is None or dc is None:
        return "ERR ARG"
    lesion = store.lesions.get(lid)
    if lesion is None:
        return "ERR NO_LESION"
    store.undo.append({"kind": "restore", "lesion": lesion.snapshot()})
    lesion.area = clamp(lesion.area + da, AREA_MIN, AREA_MAX)
    lesion.contrast = clamp(lesion.contrast + dc, BP_MIN, BP_MAX)
    lesion.recompute()
    return "OK MEASURE " + lid + " " + str(lesion.sev_bp)


def cmd_update(store, args):
    if len(args) != 3:
        return "ERR ARG"
    lid, field = args[0], args[1]
    value = _int_or_none(args[2])
    if value is None:
        return "ERR ARG"
    if field not in FIELDS:
        return "ERR SYNTAX"
    lesion = store.lesions.get(lid)
    if lesion is None:
        return "ERR NO_LESION"
    store.undo.append({"kind": "restore", "lesion": lesion.snapshot()})
    if field == "area":
        lesion.area = clamp(value, AREA_MIN, AREA_MAX)
    elif field == "contrast":
        lesion.contrast = clamp(value, BP_MIN, BP_MAX)
    elif field == "margin":
        lesion.margin = clamp(value, BP_MIN, BP_MAX)
    else:
        lesion.count = clamp(value, COUNT_MIN, COUNT_MAX)
    lesion.recompute()
    return "OK UPDATE " + lid + " " + field


def cmd_delete(store, args):
    if len(args) != 1:
        return "ERR ARG"
    lid = args[0]
    lesion = store.remove_lesion(lid)
    if lesion is None:
        return "ERR NO_LESION"
    store.undo.append({"kind": "undelete", "lesion": lesion.snapshot()})
    return "OK DELETE " + lid


def _int_or_none(tok):
    from parser import parse_int
    value = parse_int(tok)
    if value is None:
        return None
    return value
