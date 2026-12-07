"""Predicate filtering, multi-key ordering, and top-K leaderboards."""

AGENT_SORTS = {"id", "score", "skill", "stealth", "strikes"}
TARGET_SORTS = {"id", "guard", "value", "status"}
STATUSES = {"all", "active", "eliminated"}


class SearchError(Exception):
    """An unsupported filter mode or sort key."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def _agent_order(agent, sort_key):
    if sort_key == "id":
        return (agent.agent_id,)
    if sort_key == "score":
        return (-agent.score, agent.agent_id)
    if sort_key == "skill":
        return (-agent.skill, agent.agent_id)
    if sort_key == "stealth":
        return (-agent.stealth, agent.agent_id)
    return (-agent.strikes, agent.agent_id)


def filter_agents(registry, status, sort_key, limit):
    """Select agents and apply a descending numeric order with id tie-break."""
    if status not in STATUSES:
        raise SearchError("ARG")
    if sort_key not in AGENT_SORTS:
        raise SearchError("ARG")
    rows = []
    if status != "eliminated":
        rows = list(registry.agents.values())
    rows.sort(key=lambda agent: _agent_order(agent, sort_key))
    return rows[:limit]


def _target_order(target, sort_key):
    if sort_key == "id":
        return (target.target_id,)
    if sort_key == "guard":
        return (-target.guard, target.target_id)
    if sort_key == "value":
        return (-target.value, target.target_id)
    state = 0 if target.active else 1
    return (state, target.target_id)


def filter_targets(registry, status, sort_key, limit):
    """Select targets by lifecycle state and a requested ordering."""
    if status not in STATUSES:
        raise SearchError("ARG")
    if sort_key not in TARGET_SORTS:
        raise SearchError("ARG")
    rows = []
    for target in registry.targets.values():
        if status == "active" and not target.active:
            continue
        if status == "eliminated" and target.active:
            continue
        rows.append(target)
    rows.sort(key=lambda target: _target_order(target, sort_key))
    return rows[:limit]


def leaderboard(registry, limit):
    """Rank agents by score, then strikes, then identifier."""
    rows = list(registry.agents.values())
    rows.sort(key=lambda agent: (-agent.score, -agent.strikes, agent.agent_id))
    return rows[:limit]
