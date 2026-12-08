"""Indexed client repository with cloneable snapshots and aggregates."""

from domain import Client


class Registry:
    """Dictionary-backed client store keyed by canonical client ID."""

    def __init__(self):
        self.clients = {}

    def add(self, client):
        """Insert a previously validated client."""
        self.clients[client.cid] = client

    def find(self, cid):
        """Look up a client or return None."""
        return self.clients.get(cid)

    def count(self):
        """Number of registered clients."""
        return len(self.clients)

    def ordered(self):
        """Clients in ascending ID order for stable scans."""
        return [self.clients[cid] for cid in sorted(self.clients)]

    def totals(self):
        """Aggregate (count, budget, invested) counters."""
        total_budget = 0
        total_invested = 0
        for client in self.clients.values():
            total_budget += client.budget
            total_invested += sum(client.allocations.values())
        return len(self.clients), total_budget, total_invested

    def snapshot(self):
        """Deep-copy the complete registry state."""
        return [clone_client(client) for client in self.ordered()]

    def restore(self, snapshot):
        """Replace live state with a defensive copy of a snapshot."""
        self.clients = {client.cid: clone_client(client) for client in snapshot}


def clone_client(client):
    """Copy a client and its allocation slots."""
    return Client(client.cid, client.name, client.budget, client.risk, dict(client.allocations))
