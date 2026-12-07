"""Read-only predicate filtering, deterministic sorting and leaderboards."""
from domain import STATUSES
from lexer import LexError, read_choice, read_int, read_token, require_keys

FILTER_KEYS = {
    "id", "role", "status", "zone", "min_score", "max_score", "sort", "limit"
}
SORT_KEYS = ("score_desc", "score_asc", "id_asc", "call_asc", "threat_desc")


def sort_agents(agents, order):
    """Return a new list ordered by an explicit deterministic sort policy."""
    if order == "score_desc":
        return sorted(agents, key=lambda a: (-a["score"], -a["kills"], a["id"]))
    if order == "score_asc":
        return sorted(agents, key=lambda a: (a["score"], a["id"]))
    if order == "id_asc":
        return sorted(agents, key=lambda a: a["id"])
    if order == "call_asc":
        return sorted(agents, key=lambda a: (a["call"], a["id"]))
    if order == "threat_desc":
        return sorted(agents, key=lambda a: (-a["threat"], a["id"]))
    raise LexError("BAD_ARG")


def filter_agents(repository, args):
    """Apply optional range/equality filters, then sort and limit."""
    require_keys(args, FILTER_KEYS, ())
    agent_id = read_int(args, "id", 1, 999999, required=False)
    role = read_choice(args, "role", ("assault", "recon", "support", "heavy"), required=False)
    status = read_choice(args, "status", STATUSES, required=False)
    zone = read_token(args, "zone", required=False, lower=True)
    minimum = read_int(args, "min_score", 0, 2000000000, required=False)
    maximum = read_int(args, "max_score", 0, 2000000000, required=False)
    limit = read_int(args, "limit", 0, MAX_LIMIT, required=False)
    order = read_choice(args, "sort", SORT_KEYS, required=False) or "score_desc"
    if minimum is not None and maximum is not None and minimum > maximum:
        raise LexError("BAD_ARG")
    matched = []
    for agent in repository.values():
        if agent_id is not None and agent["id"] != agent_id:
            continue
        if role is not None and agent["role"] != role:
            continue
        if status is not None and agent["status"] != status:
            continue
        if zone is not None and agent["zone"] != zone:
            continue
        if minimum is not None and agent["score"] < minimum:
            continue
        if maximum is not None and agent["score"] > maximum:
            continue
        matched.append(agent)
    ordered = sort_agents(matched, order)
    shown = ordered if limit is None else ordered[:limit]
    lines = [f"FILTER count={len(shown)} matched={len(matched)}"]
    from domain import agent_line
    lines.extend(agent_line(agent) for agent in shown)
    return lines


MAX_LIMIT = 1000
