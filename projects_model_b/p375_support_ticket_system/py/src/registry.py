"""Indexed in-memory ticket repository."""
from domain import copy_ticket


class TicketRegistry:
    def __init__(self):
        self._items = {}
        self._revision = 0

    def add(self, ticket):
        self._items[ticket.ticket_id] = ticket
        self._revision += 1

    def get(self, ticket_id):
        return self._items.get(ticket_id)

    def has(self, ticket_id):
        return ticket_id in self._items

    def remove(self, ticket_id):
        return self._items.pop(ticket_id, None)

    def put(self, ticket):
        if ticket is not None:
            self._items[ticket.ticket_id] = ticket
            self._revision += 1

    def clear(self):
        self._items.clear()
        self._revision += 1

    def count(self):
        return len(self._items)

    def revision(self):
        return self._revision

    def all_tickets(self):
        return [copy_ticket(ticket) for ticket in self._items.values()]
