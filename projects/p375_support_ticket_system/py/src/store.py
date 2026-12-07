"""Ticket entity, ticket table and snapshot/restore support."""

MAX_TICKETS = 200


class Ticket:
    def __init__(self, tid, priority, minutes, agent, subject, state="OPEN"):
        self.tid = tid
        self.priority = priority
        self.minutes = minutes
        self.agent = agent
        self.subject = subject
        self.state = state
        self.escalated = 0

    def copy(self):
        other = Ticket(self.tid, self.priority, self.minutes, self.agent,
                       self.subject, self.state)
        other.escalated = self.escalated
        return other


class Store:
    def __init__(self, capacity=MAX_TICKETS):
        self.capacity = capacity
        self.items = []
        self.seq = 0
        self.commands = 0

    def count(self):
        return len(self.items)

    def find(self, tid):
        index = 0
        while index < len(self.items):
            if self.items[index].tid == tid:
                return self.items[index]
            index += 1
        return None

    def add(self, item):
        if len(self.items) >= self.capacity:
            return False
        self.items.append(item)
        self.seq += 1
        return True

    def remove_state(self, state):
        kept = []
        removed = 0
        for item in self.items:
            if item.state == state:
                removed += 1
            else:
                kept.append(item)
        self.items = kept
        return removed

    def snapshot(self):
        return [item.copy() for item in self.items]

    def restore(self, snapshot):
        self.items = [item.copy() for item in snapshot]
