"""Stateful profile and mentorship operations."""

from domain import (
    MAX_CAPACITY,
    MAX_YOE,
    ROLE_PRO,
    ROLE_STUDENT,
    build_profile,
    build_request,
)
from lexer import ProtocolError, decode_enum, decode_int, decode_word, require_keys


class OperationEngine:
    """Applies validated commands and journals every successful mutation."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def _commit(self, label, snapshot):
        self.journal.record(snapshot, label)

    def register(self, args):
        require_keys(
            args, ("id", "name", "role", "field", "city"), ("yoe", "capacity")
        )
        uid = decode_word(args["id"], 16)
        name = decode_word(args["name"], 24)
        role = decode_enum(args["role"], (ROLE_STUDENT, ROLE_PRO))
        field = decode_word(args["field"], 16)
        city = decode_word(args["city"], 16)
        if role == ROLE_STUDENT:
            yoe = decode_int(args.get("yoe", "0"), 0, 0) if "yoe" in args else 0
            capacity = decode_int(args["capacity"], 0, 0) if "capacity" in args else 0
        else:
            yoe = decode_int(args.get("yoe", "0"), 0, MAX_YOE)
            capacity = decode_int(args.get("capacity", "1"), 0, MAX_CAPACITY)
        if self.registry.get_user(uid) is not None:
            return "ERR EXISTS"
        profile = build_profile(uid, name, role, field, city, yoe, capacity)
        self._commit("REGISTER", self.registry.snapshot())
        self.registry.add_user(profile)
        return "OK REGISTER id={0} role={1} yoe={2} capacity={3}".format(
            uid, role, yoe, capacity
        )

    def update(self, args):
        require_keys(args, ("id",), ("field", "city", "yoe", "capacity"))
        uid = decode_word(args["id"], 16)
        current = self.registry.get_user(uid)
        if current is None:
            return "ERR NOTFOUND"
        if not any(key in args for key in ("field", "city", "yoe", "capacity")):
            raise ProtocolError("BAD_ARG")
        candidate = dict(current)
        if "field" in args:
            candidate["field"] = decode_word(args["field"], 16)
        if "city" in args:
            candidate["city"] = decode_word(args["city"], 16)
        if "yoe" in args:
            candidate["yoe"] = decode_int(args["yoe"], 0, MAX_YOE)
        if "capacity" in args:
            candidate["capacity"] = decode_int(args["capacity"], 0, MAX_CAPACITY)
        if candidate["role"] == ROLE_STUDENT:
            if candidate["yoe"] != 0 or candidate["capacity"] != 0:
                raise ProtocolError("BAD_ARG")
        self._commit("UPDATE", self.registry.snapshot())
        self.registry.replace_user(candidate)
        return "OK UPDATE id={0} field={1} city={2} yoe={3} capacity={4}".format(
            uid, candidate["field"], candidate["city"], candidate["yoe"],
            candidate["capacity"]
        )

    def remove(self, args):
        require_keys(args, ("id",))
        uid = decode_word(args["id"], 16)
        if self.registry.get_user(uid) is None:
            return "ERR NOTFOUND"
        self._commit("REMOVE", self.registry.snapshot())
        dropped = self.registry.remove_user(uid)
        return "OK REMOVE id={0} requests={1}".format(uid, dropped)

    def mentor(self, args):
        require_keys(args, ("action",), ("mentor", "mentee", "req"))
        action = decode_enum(args["action"], ("request", "accept", "decline"))
        if action == "request":
            require_keys(args, ("action", "mentor", "mentee"))
            return self._request(args)
        require_keys(args, ("action", "req"))
        return self._resolve(args, action)

    def _request(self, args):
        mentor_id = decode_word(args["mentor"], 16)
        mentee_id = decode_word(args["mentee"], 16)
        mentor = self.registry.get_user(mentor_id)
        mentee = self.registry.get_user(mentee_id)
        if mentor is None or mentee is None:
            return "ERR NOTFOUND"
        if mentor["role"] != ROLE_PRO or mentee["role"] != ROLE_STUDENT:
            return "ERR BAD_ARG"
        if not mentor["active"] or not mentee["active"]:
            return "ERR STATE"
        if self.registry.pair_request(mentor_id, mentee_id) is not None:
            return "ERR EXISTS"
        if self.registry.accepted_for(mentor_id) >= mentor["capacity"]:
            return "ERR CAPACITY"
        rid = self.registry.next_request_id()
        request = build_request(rid, mentor_id, mentee_id)
        self._commit("REQUEST", self.registry.snapshot())
        self.registry.add_request(request)
        return "OK REQUEST rid={0} status=pending mentor={1} mentee={2}".format(
            rid, mentor_id, mentee_id
        )

    def _resolve(self, args, action):
        rid = decode_word(args["req"], 16)
        request = self.registry.get_request(rid)
        if request is None:
            return "ERR NOTFOUND"
        if request["status"] != "pending":
            return "ERR STATE"
        mentor = self.registry.get_user(request["mentor"])
        mentee = self.registry.get_user(request["mentee"])
        if mentor is None or mentee is None:
            return "ERR STATE"
        if action == "accept":
            if not mentor["active"] or not mentee["active"]:
                return "ERR STATE"
            if self.registry.accepted_for(mentor["id"]) >= mentor["capacity"]:
                return "ERR CAPACITY"
            status = "accepted"
        else:
            status = "declined"
        self._commit("RESOLVE", self.registry.snapshot())
        request["status"] = status
        return "OK RESOLVE rid={0} status={1} mentor={2} mentee={3}".format(
            rid, status, request["mentor"], request["mentee"]
        )

    def rollback(self, args):
        require_keys(args, ("steps",))
        steps = decode_int(args["steps"], 1, 100000)
        if self.journal.size() == 0:
            return "ERR EMPTY"
        if not self.journal.can_rewind(steps):
            return "ERR RANGE"
        snapshot = self.journal.rewind(steps)
        self.registry.restore(snapshot)
        return "OK ROLLBACK steps={0} users={1} requests={2}".format(
            steps, len(self.registry.users), len(self.registry.requests)
        )
