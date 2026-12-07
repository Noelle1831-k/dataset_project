"""Indexed in-memory user repository with snapshot support."""

import copy


class Repository:
    """User table plus the monotonic plan-id allocator."""

    def __init__(self):
        self.users = {}
        self.next_plan = 1

    def get(self, user_id):
        return self.users.get(user_id)

    def has(self, user_id):
        return user_id in self.users

    def add(self, user):
        self.users[user.user_id] = user

    def remove(self, user_id):
        if user_id in self.users:
            del self.users[user_id]
            return True
        return False

    def count(self):
        return len(self.users)

    def values(self):
        return [self.users[key] for key in sorted(self.users)]

    def allocate_plan_id(self):
        plan_id = "P%04d" % self.next_plan
        self.next_plan += 1
        return plan_id

    def snapshot(self):
        return {
            "users": copy.deepcopy(self.users),
            "next_plan": self.next_plan,
        }

    def restore(self, snapshot):
        self.users = copy.deepcopy(snapshot["users"])
        self.next_plan = snapshot["next_plan"]

    def counters(self):
        total_days = 0
        total_load = 0
        for user in self.users.values():
            if user.plan is not None:
                total_days += len(user.plan.sessions)
                total_load += user.plan.total_load
        return (len(self.users), total_days, total_load)
