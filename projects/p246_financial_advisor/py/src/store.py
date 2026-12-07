"""Core entity containers, indexing and capacity state for the advisor game."""

BUCKETS = 4
HISTORY_LIMIT = 64


class Client(object):
    """A single advisory client with capital, goal and allocation buckets."""

    def __init__(self, cid, name, risk, capital, goal):
        self.cid = cid
        self.name = name
        self.risk = risk
        self.capital = capital
        self.goal = goal
        self.alloc = [2500, 2500, 2500, 2500]
        self.score = 0
        self.active = True

    def snapshot(self):
        """Copy the mutable fields used by the undo stack."""
        return {
            "cid": self.cid,
            "name": self.name,
            "risk": self.risk,
            "capital": self.capital,
            "goal": self.goal,
            "alloc": list(self.alloc),
            "score": self.score,
            "active": self.active,
        }


class Store(object):
    """Primary game state: ordered clients, firm wealth and history stack."""

    def __init__(self):
        self.tick = 0
        self.wealth = 0
        self.capacity = 0
        self.clients = []
        self.by_id = {}
        self.history = []

    def reset(self, cash, capacity):
        """Reinitialize the whole world, discarding every client."""
        self.tick = 0
        self.wealth = cash
        self.capacity = capacity
        self.clients = []
        self.by_id = {}
        self.history = []

    def find(self, cid):
        """Look up a client record by id, or None when absent."""
        return self.by_id.get(cid)

    def add(self, client):
        """Insert a client and keep the id index in sync."""
        self.clients.append(client)
        self.by_id[client.cid] = client

    def active_count(self):
        """Number of clients still flagged active."""
        total = 0
        for cl in self.clients:
            if cl.active:
                total += 1
        return total

    def push_history(self, entry):
        """Record an inverse snapshot, trimming oldest beyond the limit."""
        self.history.append(entry)
        while len(self.history) > HISTORY_LIMIT:
            self.history.pop(0)

    def pop_history(self):
        """Remove and return the newest inverse snapshot."""
        if not self.history:
            return None
        return self.history.pop()
