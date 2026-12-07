"""Predicate filtering, deterministic multi-key sorting, and ranking."""
from domain import compute_score
from lexer import valid_status, valid_agent, valid_priority, valid_category, decode_int
import metrics


def _matches(ticket, status, agent, priority, category):
    if status is not None and ticket.status != status:
        return False
    if agent is not None and ticket.agent != agent:
        return False
    if priority is not None and ticket.priority != priority:
        return False
    if category is not None and ticket.category != category:
        return False
    return True


def _sort_key(mode):
    if mode == "agent":
        return lambda t: (t.agent, t.ticket_id)
    if mode == "priority":
        return lambda t: (-t.priority, -compute_score(t), t.ticket_id)
    if mode == "score":
        return lambda t: (-compute_score(t), -t.priority, t.ticket_id)
    return lambda t: t.ticket_id


def apply_filter(registry, pairs):
    allowed = {"status", "agent", "priority", "category", "sort", "limit"}
    if any(key not in allowed for key in pairs):
        return ["ERR SYNTAX"]
    status = valid_status(pairs["status"]) if "status" in pairs else None
    agent = valid_agent(pairs["agent"]) if "agent" in pairs else None
    priority = valid_priority(pairs["priority"]) if "priority" in pairs else None
    category = valid_category(pairs["category"]) if "category" in pairs else None
    if any(key in pairs for key in ("status", "agent", "priority", "category")):
        if ("status" in pairs and status is None) or ("agent" in pairs and agent is None):
            return ["ERR ARG"]
        if ("priority" in pairs and priority is None) or ("category" in pairs and category is None):
            return ["ERR ARG"]
    mode = pairs.get("sort", "id")
    if mode not in ("id", "agent", "priority", "score"):
        return ["ERR ARG"]
    limit = decode_int(pairs.get("limit", "50"))
    if limit is None or limit < 1 or limit > 50:
        return ["ERR ARG"]
    found = [t for t in registry.all_tickets()
             if _matches(t, status, agent, priority, category)]
    found.sort(key=_sort_key(mode))
    return metrics.render_filter(found, limit)


def leaderboard(registry, pairs):
    if any(key not in {"limit"} for key in pairs):
        return ["ERR SYNTAX"]
    limit = decode_int(pairs.get("limit", "5"))
    if limit is None or limit < 1 or limit > 50:
        return ["ERR ARG"]
    groups = {}
    for ticket in registry.all_tickets():
        group = groups.setdefault(ticket.agent, {"agent": ticket.agent, "tickets": 0,
                                                  "score": 0, "resolved": 0, "escalated": 0})
        group["tickets"] += 1
        group["score"] += compute_score(ticket)
        if ticket.status == "RESOLVED":
            group["resolved"] += 1
        if ticket.status == "ESCALATED":
            group["escalated"] += 1
    rows = sorted(groups.values(), key=lambda g: (-g["score"], -g["resolved"],
                                                  -g["tickets"], g["agent"]))
    return metrics.render_leaderboard(rows, limit)
