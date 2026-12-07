"""Indexed in-memory repositories and aggregate counters."""

from domain import clone_profile, clone_request


class Registry:
    """Owns profiles and requests and exposes deterministic lookups."""

    def __init__(self):
        self.users = {}
        self.requests = {}

    def add_user(self, profile):
        self.users[profile["id"]] = profile

    def get_user(self, uid):
        return self.users.get(uid)

    def replace_user(self, profile):
        self.users[profile["id"]] = profile

    def remove_user(self, uid):
        removed = 0
        for rid in sorted(self.requests):
            item = self.requests[rid]
            if item["mentor"] == uid or item["mentee"] == uid:
                del self.requests[rid]
                removed += 1
        self.users.pop(uid, None)
        return removed

    def add_request(self, request):
        self.requests[request["rid"]] = request

    def get_request(self, rid):
        return self.requests.get(rid)

    def pair_request(self, mentor, mentee):
        for rid in sorted(self.requests):
            item = self.requests[rid]
            if item["mentor"] == mentor and item["mentee"] == mentee:
                if item["status"] in ("pending", "accepted"):
                    return item
        return None

    def status_count(self, status):
        return sum(1 for item in self.requests.values() if item["status"] == status)

    def accepted_for(self, uid):
        return sum(
            1
            for item in self.requests.values()
            if item["mentor"] == uid and item["status"] == "accepted"
        )

    def declined_for(self, uid):
        return sum(
            1
            for item in self.requests.values()
            if item["mentor"] == uid and item["status"] == "declined"
        )

    def next_request_id(self):
        highest = 0
        for rid in self.requests:
            tail = rid[1:]
            if tail.isdigit() and int(tail) > highest:
                highest = int(tail)
        return "R{0}".format(highest + 1)

    def snapshot(self):
        users = [clone_profile(self.users[key]) for key in sorted(self.users)]
        rows = [clone_request(self.requests[key]) for key in sorted(self.requests)]
        return {"users": users, "requests": rows}

    def restore(self, snap):
        self.users = {row["id"]: clone_profile(row) for row in snap["users"]}
        self.requests = {row["rid"]: clone_request(row) for row in snap["requests"]}
