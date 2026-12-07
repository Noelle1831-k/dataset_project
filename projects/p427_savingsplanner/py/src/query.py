"""Prefix scans and account listing predicates."""

from analytics import progress_bps


def matches_prefix(acc_id, prefix):
    """A '-' prefix is the wildcard; otherwise byte-wise startswith."""
    if prefix == "-":
        return True
    return acc_id.startswith(prefix)


def query_accounts(store, prefix):
    """List matching accounts by ascending identifier."""
    rows = []
    for acc in store.snapshot():
        if matches_prefix(acc["id"], prefix):
            rows.append(acc)
    lines = ["QLIST " + str(len(rows))]
    for acc in rows:
        bps = progress_bps(acc["balance"], acc["target"])
        lines.append(
            "Q " + acc["id"] + " " + str(acc["balance"]) + " "
            + str(acc["target"]) + " " + str(bps)
        )
    return lines
