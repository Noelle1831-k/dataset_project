"""Validated state transitions for profiles, requests, and messages."""

import history as journal
import parser
import store

ERR_ARGS = "ERR ARGS"


def add_profile(store_obj, history, args):
    if len(args) != 5:
        return ERR_ARGS
    ident, role, field, score_tok, cap_tok = args
    if not parser.is_ident(ident):
        return "ERR ID"
    if not parser.is_role(role):
        return "ERR ROLE"
    if not parser.is_field(field):
        return "ERR FIELD"
    score = parser.in_range(score_tok, 0, 100)
    if score is None:
        return "ERR SCORE"
    cap = parser.in_range(cap_tok, 0, 10)
    if cap is None:
        return "ERR CAP"
    if role != "pro" and cap != 0:
        return "ERR CAP"
    if store.get_profile(store_obj, ident) is not None:
        return "ERR EXISTS"
    store.add_profile(store_obj, ident, role, field, score, cap)
    journal.record_add_profile(history, ident)
    return "OK PROFILE " + ident


def update_profile(store_obj, history, args):
    if len(args) != 4:
        return ERR_ARGS
    ident, field, score_tok, cap_tok = args
    if not parser.is_ident(ident):
        return "ERR ID"
    if not parser.is_field(field):
        return "ERR FIELD"
    score = parser.in_range(score_tok, 0, 100)
    if score is None:
        return "ERR SCORE"
    cap = parser.in_range(cap_tok, 0, 10)
    if cap is None:
        return "ERR CAP"
    profile = store.get_profile(store_obj, ident)
    if profile is None:
        return "ERR NOUSER"
    if profile["role"] != "pro" and cap != 0:
        return "ERR CAP"
    accepted = store.accepted_for_pro(store_obj, ident)
    if profile["role"] == "pro" and cap < accepted:
        return "ERR CAPACITY"
    old = {"field": profile["field"], "score": profile["score"],
           "cap": profile["cap"]}
    journal.record_update_profile(history, ident, old)
    profile["field"] = field
    profile["score"] = score
    profile["cap"] = cap
    return "OK PROFILE " + ident


def delete_profile(store_obj, history, args):
    if len(args) != 1:
        return ERR_ARGS
    ident = args[0]
    if not parser.is_ident(ident):
        return "ERR ID"
    profile = store.get_profile(store_obj, ident)
    if profile is None:
        return "ERR NOUSER"
    if store.has_reference(store_obj, ident):
        return "ERR BUSY"
    journal.record_delete_profile(history, profile)
    store.remove_profile(store_obj, ident)
    return "OK PROFILE " + ident


def new_request(store_obj, history, args):
    if len(args) != 2:
        return ERR_ARGS
    student, pro = args
    if not parser.is_ident(student) or not parser.is_ident(pro):
        return "ERR ID"
    student_profile = store.get_profile(store_obj, student)
    pro_profile = store.get_profile(store_obj, pro)
    if student_profile is None or pro_profile is None:
        return "ERR NOUSER"
    if student_profile["role"] not in ("student", "grad"):
        return "ERR ROLE"
    if pro_profile["role"] != "pro":
        return "ERR ROLE"
    if student == pro:
        return "ERR SELF"
    if store.find_pair_request(store_obj, student, pro) is not None:
        return "ERR DUPREQ"
    rid = store.add_request(store_obj, student, pro)
    journal.record_new_request(history, rid)
    return "OK REQUEST " + rid


def respond_request(store_obj, history, args):
    if len(args) != 2:
        return ERR_ARGS
    rid, action = args
    if not parser.is_ident(rid):
        return "ERR ID"
    if action not in ("accept", "decline"):
        return "ERR ARGS"
    req = store.get_request(store_obj, rid)
    if req is None:
        return "ERR NOREQ"
    if req["status"] != "pending":
        return "ERR REQSTATE"
    if action == "accept":
        cap = store.get_profile(store_obj, req["pro"])["cap"]
        if store.accepted_for_pro(store_obj, req["pro"]) >= cap:
            return "ERR CAPACITY"
        req["status"] = "accepted"
        journal.record_response(history, rid)
        return "OK REQUEST " + rid + " ACCEPTED"
    req["status"] = "declined"
    journal.record_response(history, rid)
    return "OK REQUEST " + rid + " DECLINED"


def send_message(store_obj, history, args):
    if len(args) < 2:
        return ERR_ARGS
    sender, receiver = args[0], args[1]
    if not parser.is_ident(sender) or not parser.is_ident(receiver):
        return "ERR ID"
    if store.get_profile(store_obj, sender) is None:
        return "ERR NOUSER"
    if store.get_profile(store_obj, receiver) is None:
        return "ERR NOUSER"
    if sender == receiver:
        return "ERR SELF"
    if not store.accepted_pair(store_obj, sender, receiver):
        return "ERR NOTCONNECTED"
    text = parser.normalize_text(args[2:])
    if text is None:
        return "ERR TEXT"
    seq = store.add_message(store_obj, sender, receiver, text)
    journal.record_message(history, seq)
    return "OK MSG m" + str(seq)
