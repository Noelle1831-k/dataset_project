"""Integer statistics and canonical output formatters."""
from domain import compute_score


def mean_score(values):
    if not values:
        return 0
    total = 0
    for value in values:
        total += value
    return total // len(values)


def median_score(values):
    if not values:
        return 0
    ordered = sorted(values)
    middle = len(ordered) // 2
    if len(ordered) % 2 == 1:
        return ordered[middle]
    return (ordered[middle - 1] + ordered[middle]) // 2


def render_ticket(ticket):
    return "TICKET id=%s agent=%s priority=%d category=%s status=%s updates=%d score=%d" % (
        ticket.ticket_id, ticket.agent, ticket.priority, ticket.category,
        ticket.status, ticket.updates, compute_score(ticket))


def render_inspection(ticket, threshold):
    return "OK INSPECT id=%s agent=%s priority=%d category=%s status=%s updates=%d score=%d threshold=%d" % (
        ticket.ticket_id, ticket.agent, ticket.priority, ticket.category,
        ticket.status, ticket.updates, compute_score(ticket), threshold)


def render_filter(tickets, limit):
    values = [compute_score(ticket) for ticket in tickets]
    lines = ["OK FILTER count=%d avg=%d max=%d median=%d" % (
        len(tickets), mean_score(values), max(values) if values else 0, median_score(values))]
    shown = 0
    for ticket in tickets:
        if shown >= limit:
            break
        lines.append(render_ticket(ticket))
        shown += 1
    return lines


def render_leaderboard(rows, limit):
    lines = ["OK LEADERBOARD count=%d" % len(rows)]
    rank = 0
    for row in rows:
        if rank >= limit:
            break
        rank += 1
        lines.append("RANK rank=%d agent=%s tickets=%d score=%d escalated=%d resolved=%d" % (
            rank, row["agent"], row["tickets"], row["score"],
            row["escalated"], row["resolved"]))
    return lines
