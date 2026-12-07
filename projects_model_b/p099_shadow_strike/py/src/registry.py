"""Indexed repositories and aggregate counters for mission entities."""

from domain import MAX_AGENTS, MAX_TARGETS


class RegistryError(Exception):
    """An indexed lookup or capacity violation."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


class Registry:
    """Two identifier maps with explicit capacity and rollback helpers."""

    def __init__(self):
        self.agents = {}
        self.targets = {}

    def add_agent(self, agent):
        """Insert an agent, rejecting duplicates and overflow."""
        if agent.agent_id in self.agents:
            raise RegistryError("DUPLICATE")
        if len(self.agents) >= MAX_AGENTS:
            raise RegistryError("LIMIT")
        self.agents[agent.agent_id] = agent
        return agent

    def add_target(self, target):
        """Insert a target, rejecting duplicates and overflow."""
        if target.target_id in self.targets:
            raise RegistryError("DUPLICATE")
        if len(self.targets) >= MAX_TARGETS:
            raise RegistryError("LIMIT")
        self.targets[target.target_id] = target
        return target

    def get_agent(self, agent_id):
        """Look up an agent by exact identifier."""
        agent = self.agents.get(agent_id)
        if agent is None:
            raise RegistryError("NOT_FOUND")
        return agent

    def get_target(self, target_id):
        """Look up a target by exact identifier."""
        target = self.targets.get(target_id)
        if target is None:
            raise RegistryError("NOT_FOUND")
        return target

    def remove_agent(self, agent_id):
        """Remove an agent during journal reversal."""
        if agent_id in self.agents:
            del self.agents[agent_id]
            return True
        return False

    def remove_target(self, target_id):
        """Remove a target during journal reversal."""
        if target_id in self.targets:
            del self.targets[target_id]
            return True
        return False

    def agent_count(self):
        """Number of registered assassins."""
        return len(self.agents)

    def target_count(self):
        """Number of registered objectives."""
        return len(self.targets)

    def active_targets(self):
        """Count targets that can still be struck."""
        total = 0
        for target in self.targets.values():
            if target.active:
                total += 1
        return total

    def eliminated_targets(self):
        """Count consumed objectives."""
        total = 0
        for target in self.targets.values():
            if not target.active:
                total += 1
        return total

    def total_score(self):
        """Sum every agent's accumulated strike score."""
        total = 0
        for agent in self.agents.values():
            total += agent.score
        return total
