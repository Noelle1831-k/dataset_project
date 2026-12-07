"""Deterministic multi-key ranking for savings progress."""

from analytics import progress_bps


def rank_key(acc):
    """Progress desc, then balance desc, then identifier asc."""
    return (-progress_bps(acc["balance"], acc["target"]), -acc["balance"], acc["id"])


def top_accounts(store, limit):
    """Return at most `limit` accounts in rank order."""
    rows = sorted(store.accounts.values(), key=rank_key)
    take = limit
    if take > len(rows):
        take = len(rows)
    picked = []
    i = 0
    while i < take:
        picked.append(rows[i])
        i += 1
    return picked


def render_top(store, limit):
    """Format the TOPLIST report block."""
    picked = top_accounts(store, limit)
    lines = ["TOPLIST " + str(len(picked))]
    pos = 1
    for acc in picked:
        bps = progress_bps(acc["balance"], acc["target"])
        lines.append(
            "TOP " + str(pos) + " " + acc["id"] + " " + str(bps) + " "
            + str(acc["balance"])
        )
        pos += 1
    return lines
