"""Filtering, range scans and listing predicates over the lesion store."""

from parser import tier_of, parse_int


def sort_key(lesion):
    return (-lesion.sev_bp, lesion.lid)


def ordered_lesions(lesions):
    return sorted(lesions, key=sort_key)


def cmd_query(store, args):
    if len(args) != 1:
        return "ERR ARG"
    sid = args[0]
    if not store.has_study(sid):
        return "ERR NO_STUDY"
    lesions = store.lesions_of(sid)
    if not lesions:
        return "QUERY " + sid + " EMPTY"
    lines = []
    for lesion in ordered_lesions(lesions):
        tier = tier_of(lesion.sev_bp)
        lines.append("LESION " + lesion.lid + " " + str(lesion.sev_bp) + " " + tier)
    return "\n".join(lines)


def filter_min_severity(lesions, floor_bp):
    out = []
    for lesion in lesions:
        if lesion.sev_bp < floor_bp:
            continue
        out.append(lesion)
    return out


def filter_malignant(lesions):
    out = []
    for lesion in lesions:
        if lesion.malignant != 1:
            continue
        out.append(lesion)
    return out


def match_field(lesion, field, value):
    if field == "area":
        return lesion.area == value
    if field == "contrast":
        return lesion.contrast == value
    if field == "margin":
        return lesion.margin == value
    if field == "count":
        return lesion.count == value
    return False


def scan(store, field, value):
    hits = []
    for lid in sorted(store.lesions.keys()):
        lesion = store.lesions[lid]
        if match_field(lesion, field, value):
            hits.append(lesion)
    return hits


def region_count(store, region):
    total = 0
    for lid in store.lesions:
        lesion = store.lesions[lid]
        study = store.studies.get(lesion.sid)
        if study is not None and study.region == region:
            total += 1
    return total


def parse_rank_args(args):
    if len(args) != 1:
        return None
    k = parse_int(args[0])
    if k is None or k < 1:
        return None
    return k
