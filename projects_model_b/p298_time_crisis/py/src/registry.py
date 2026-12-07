"""Indexed agent repository with deterministic snapshot support."""

MAX_AGENTS = 128


class Repository:
    """Stores agents by integer ID while preserving insertion order."""

    def __init__(self):
        self._agents = {}
        self._order = []

    def __len__(self):
        return len(self._agents)

    def contains(self, agent_id):
        return agent_id in self._agents

    def get(self, agent_id):
        return self._agents.get(agent_id)

    def add(self, agent):
        if agent["id"] in self._agents:
            return False
        if len(self._agents) >= MAX_AGENTS:
            raise CapacityError()
        self._agents[agent["id"]] = agent
        self._order.append(agent["id"])
        return True

    def values(self):
        """Return live records in stable insertion order."""
        return [self._agents[agent_id] for agent_id in self._order if agent_id in self._agents]

    def snapshot(self):
        """Deep-enough copy of every mutable record."""
        return [dict(self._agents[agent_id]) for agent_id in self._order]

    def restore(self, snapshot):
        """Rebuild indexes from a previously captured record list."""
        self._agents = {}
        self._order = []
        for source in snapshot:
            agent = dict(source)
            self._agents[agent["id"]] = agent
            self._order.append(agent["id"])

    def status_counts(self):
        counts = {"active": 0, "alert": 0, "critical": 0}
        for agent in self.values():
            counts[agent["status"]] += 1
        return counts


class CapacityError(Exception):
    """Raised when the fixed-size registry cannot accept another agent."""
