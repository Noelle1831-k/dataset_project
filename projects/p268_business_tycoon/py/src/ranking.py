"""Deterministic multi-key ranking of the workforce."""

from parser import arg_int, in_range, need


def score_of(rec):
    """Productivity score: quadratic skill reward normalized by salary."""
    return rec["skill"] * rec["skill"] * 100 // (rec["salary"] + 1)


def rank(state, toks):
    """Emit the best k employees ordered by score, skill, salary and id."""
    need(toks, 2)
    k = in_range(arg_int(toks, 1), 1, 1000)
    rows = []
    for emp_id in state.emp_ids():
        rec = state.employees[emp_id]
        rows.append((score_of(rec), rec))
    rows.sort(
        key=lambda pair: (
            -pair[0],
            -pair[1]["skill"],
            pair[1]["salary"],
            pair[1]["id"],
        )
    )
    out = []
    for index in range(len(rows)):
        if index >= k:
            break
        sc, rec = rows[index]
        out.append("TOP %d %d %s %d" % (index + 1, rec["id"], rec["name"], sc))
    out.append("END %d" % len(out))
    return out
