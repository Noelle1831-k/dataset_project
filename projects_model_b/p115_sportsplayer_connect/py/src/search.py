"""Predicate filtering, partner ranking, and deterministic sorting."""

from lexer import parse_int, is_sport, SORTS
from domain import can_match


def best_partner(registry, subject):
    """Choose the closest compatible partner with stable tuple ordering."""
    best = None
    best_avail = 0
    best_skill = 0
    for athlete in registry.all():
        if not can_match(subject, athlete):
            continue
        avail_gap = abs(subject.avail - athlete.avail)
        skill_gap = abs(subject.skill - athlete.skill)
        rank = (avail_gap, skill_gap, athlete.id)
        if best is None or rank < best:
            best = rank
            best_avail = avail_gap
            best_skill = skill_gap
    if best is None:
        return None, 0, 0
    return registry.get(best[2]), best_avail, best_skill


def parse_filter(args):
    """Decode filter assignments into a normalized predicate map."""
    options = {"sport": None, "skill_min": 1, "avail_min": 1,
               "avail_max": 40, "sort": "id", "limit": 50}
    seen = {}
    for token in args:
        if token.count("=") != 1:
            return None, "ARG"
        key, raw = token.split("=", 1)
        if key not in options or key in seen:
            return None, "ARG"
        seen[key] = True
        if key == "sport":
            if not is_sport(raw):
                return None, "ARG"
            options[key] = raw
        elif key == "sort":
            if raw not in SORTS:
                return None, "ARG"
            options[key] = raw
        elif key == "limit":
            value = parse_int(raw, 1, 50)
            if value is None:
                return None, "ARG"
            options[key] = value
        else:
            value = parse_int(raw, 1, 40)
            if value is None:
                return None, "ARG"
            options[key] = value
    if options["avail_min"] > options["avail_max"]:
        return None, "ARG"
    return options, None


def filter_rows(registry, args):
    """Apply predicates, canonical ordering, and top-K limiting."""
    options, error = parse_filter(args)
    if error:
        return None, error
    rows = []
    for athlete in registry.all():
        if options["sport"] is not None and athlete.sport != options["sport"]:
            continue
        if athlete.skill < options["skill_min"]:
            continue
        if athlete.avail < options["avail_min"] or athlete.avail > options["avail_max"]:
            continue
        rows.append(athlete)
    mode = options["sort"]
    if mode == "skill":
        rows.sort(key=lambda a: (-a.skill, -a.avail, a.id))
    elif mode == "avail":
        rows.sort(key=lambda a: (-a.avail, -a.skill, a.id))
    else:
        rows.sort(key=lambda a: a.id)
    return rows[:options["limit"]], None
