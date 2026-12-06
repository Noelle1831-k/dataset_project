"""Profile filtering and inbox range scans."""

import parser
import store


def matches(profile, role, field, minimum):
    if role != "*" and profile["role"] != role:
        return False
    if field != "*" and profile["field"] != field:
        return False
    if profile["score"] < minimum:
        return False
    return True


def search(store_obj, role, field, minimum):
    rows = []
    for profile in store_obj.profiles.values():
        if matches(profile, role, field, minimum):
            rows.append(profile)
    rows.sort(key=lambda p: (-p["score"], p["id"]))
    lines = ["RESULTS " + str(len(rows))]
    for profile in rows:
        accepted = store.accepted_for(store_obj, profile["id"])
        lines.append("{} {} {} {} {} {}".format(
            profile["id"], profile["role"], profile["field"],
            profile["score"], profile["cap"], accepted))
    return "\n".join(lines)


def run_search(store_obj, args):
    if len(args) != 3:
        return "ERR ARGS"
    role, field, minimum_tok = args
    if role != "*" and not parser.is_role(role):
        return "ERR ROLE"
    if field != "*" and not parser.is_field(field):
        return "ERR FIELD"
    minimum = parser.in_range(minimum_tok, 0, 100)
    if minimum is None:
        return "ERR SCORE"
    return search(store_obj, role, field, minimum)


def inbox(store_obj, ident):
    rows = []
    for message in store_obj.messages.values():
        if message["receiver"] == ident:
            rows.append(message)
    rows.sort(key=lambda m: m["seq"])
    lines = ["INBOX " + str(len(rows))]
    for message in rows:
        lines.append("m{} {} {}".format(
            message["seq"], message["sender"], message["text"]))
    return "\n".join(lines)


def run_inbox(store_obj, args):
    if len(args) != 1:
        return "ERR ARGS"
    ident = args[0]
    if not parser.is_ident(ident):
        return "ERR ID"
    if store.get_profile(store_obj, ident) is None:
        return "ERR NOUSER"
    return inbox(store_obj, ident)
