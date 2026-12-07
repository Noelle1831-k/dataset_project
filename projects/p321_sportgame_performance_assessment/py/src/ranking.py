"""Deterministic multi-key ranking and top-K rendering."""

import query


def sort_rows(rows):
    """Order by total desc, goals desc, athlete id asc."""
    ordered = list(rows)
    ordered.sort(key=lambda row: (-row["total"], -row["goals"], row["ath_id"]))
    return ordered


def top_rows(store, min_total, limit):
    """Filtered ranking truncated to the requested depth."""
    rows = query.candidates(store, min_total)
    ordered = sort_rows(rows)
    if len(ordered) > limit:
        return ordered[:limit]
    return ordered


def format_top(rows):
    lines = ["TOP " + str(len(rows))]
    rank = 1
    for row in rows:
        lines.append(
            " ".join(
                [
                    str(rank),
                    row["ath_id"],
                    row["name"],
                    str(row["total"]),
                    str(row["records"]),
                ]
            )
        )
        rank += 1
    return "\n".join(lines)
