"""Predicate filtering, multi-key sort, and top-K discovery."""

from domain import ROLE_PRO, ROLE_STUDENT, profile_score
from lexer import ProtocolError, decode_enum, decode_int, decode_word, require_keys
from metrics import search_summary


def _ranked_rows(registry, role, field, city, minimum_yoe):
    matched = []
    for uid in sorted(registry.users):
        profile = registry.users[uid]
        if not profile["active"] or profile["role"] != role:
            continue
        if field is not None and profile["field"] != field:
            continue
        if city is not None and profile["city"] != city:
            continue
        if profile["yoe"] < minimum_yoe:
            continue
        accepted = registry.accepted_for(uid)
        declined = registry.declined_for(uid)
        matched.append(
            {
                "id": uid,
                "name": profile["name"],
                "role": profile["role"],
                "field": profile["field"],
                "city": profile["city"],
                "yoe": profile["yoe"],
                "capacity": profile["capacity"],
                "accepted": accepted,
                "declined": declined,
                "score": profile_score(profile, accepted, declined),
            }
        )
    return matched


def run_search(registry, args):
    """Validate SEARCH arguments and return ranked ROW lines plus SUMMARY."""
    require_keys(args, (), ("role", "field", "city", "minyoe", "top"))
    role = decode_enum(args.get("role", ROLE_PRO), (ROLE_STUDENT, ROLE_PRO))
    field = decode_word(args["field"], 16) if "field" in args else None
    city = decode_word(args["city"], 16) if "city" in args else None
    minimum_yoe = decode_int(args.get("minyoe", "0"), 0, 60)
    top = decode_int(args.get("top", "5"), 1, 20)
    matched = _ranked_rows(registry, role, field, city, minimum_yoe)
    matched.sort(key=lambda row: (-row["score"], -row["yoe"], row["id"]))
    visible = matched[:top]
    lines = []
    for row in visible:
        lines.append(
            "ROW id={id} name={name} role={role} field={field} city={city} "
            "yoe={yoe} capacity={capacity} accepted={accepted} declined={declined} "
            "score={score}".format(**row)
        )
    lines.append(search_summary(len(matched), len(visible), visible))
    return lines


def validate_top(text):
    """Standalone guard used by callers that need top-K bounds only."""
    value = decode_int(text, 1, 20)
    if value > 20:
        raise ProtocolError("BAD_ARG")
    return value
