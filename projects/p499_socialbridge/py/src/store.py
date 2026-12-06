"""In-memory entity containers and derived mentorship counters."""

from collections import OrderedDict


class Store:
    def __init__(self):
        self.profiles = OrderedDict()
        self.requests = OrderedDict()
        self.messages = OrderedDict()
        self.next_request = 1
        self.next_message = 1


def create_store():
    return Store()


def add_profile(store, ident, role, field, score, cap):
    store.profiles[ident] = {
        "id": ident,
        "role": role,
        "field": field,
        "score": score,
        "cap": cap,
    }


def get_profile(store, ident):
    return store.profiles.get(ident)


def remove_profile(store, ident):
    if ident in store.profiles:
        del store.profiles[ident]


def add_request(store, student, pro):
    rid = "r" + str(store.next_request)
    store.next_request += 1
    store.requests[rid] = {
        "rid": rid,
        "student": student,
        "pro": pro,
        "status": "pending",
    }
    return rid


def get_request(store, rid):
    return store.requests.get(rid)


def find_pair_request(store, left, right):
    for req in store.requests.values():
        if req["student"] == left and req["pro"] == right:
            return req
        if req["student"] == right and req["pro"] == left:
            return req
    return None


def accepted_for(store, ident):
    count = 0
    for req in store.requests.values():
        if req["status"] == "accepted":
            if req["student"] == ident or req["pro"] == ident:
                count += 1
    return count


def accepted_for_pro(store, pro_id):
    count = 0
    for req in store.requests.values():
        if req["status"] == "accepted" and req["pro"] == pro_id:
            count += 1
    return count


def has_reference(store, ident):
    for req in store.requests.values():
        if req["student"] == ident or req["pro"] == ident:
            return True
    for msg in store.messages.values():
        if msg["sender"] == ident or msg["receiver"] == ident:
            return True
    return False


def add_message(store, sender, receiver, text):
    seq = store.next_message
    store.next_message += 1
    store.messages[seq] = {
        "seq": seq,
        "sender": sender,
        "receiver": receiver,
        "text": text,
    }
    return seq


def remove_message(store, seq):
    if seq in store.messages:
        del store.messages[seq]


def accepted_pair(store, left, right):
    for req in store.requests.values():
        if req["status"] != "accepted":
            continue
        if req["student"] == left and req["pro"] == right:
            return True
        if req["student"] == right and req["pro"] == left:
            return True
    return False
