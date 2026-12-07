"""Statistical rollups and canonical report rendering."""

from domain import STATUSES


def _median(values):
    ordered = sorted(values)
    n = len(ordered)
    if n == 0:
        return 0
    if n % 2 == 1:
        return ordered[n // 2]
    return (ordered[n // 2 - 1] + ordered[n // 2]) // 2


def _percentile90(values):
    ordered = sorted(values)
    n = len(ordered)
    if n == 0:
        return 0
    index = ((90 * n + 99) // 100) - 1
    return ordered[index]


def format_row(module):
    return (
        f"ROW id={module.id} lang={module.lang} loc={module.loc} "
        f"comments={module.comments} blanks={module.blanks} deps={module.deps} "
        f"total={module.total} density={module.density}"
    )


def report_lines(modules):
    count = len(modules)
    loc_total = 0
    comment_total = 0
    blank_total = 0
    dep_total = 0
    for module in modules:
        loc_total += module.loc
        comment_total += module.comments
        blank_total += module.blanks
        dep_total += module.deps
    all_total = loc_total + comment_total + blank_total
    density = (loc_total * 10000) // all_total if all_total > 0 else 0
    status_counts = {status: 0 for status in STATUSES}
    for module in modules:
        status_counts[module.status] += 1
    locs = [module.loc for module in modules]
    deps = [module.deps for module in modules]
    lines = [
        f"SUMMARY modules={count} loc={loc_total} total={all_total} density={density}",
        (
            f"TYPES EMPTY={status_counts['EMPTY']} SMALL={status_counts['SMALL']} "
            f"MEDIUM={status_counts['MEDIUM']} LARGE={status_counts['LARGE']}"
        ),
        f"MEDIAN loc={_median(locs)} deps={_median(deps)}",
        f"P90 loc={_percentile90(locs)} deps={_percentile90(deps)}",
    ]
    if not modules:
        lines.append("TOP none")
    else:
        top = modules[0]
        for module in modules[1:]:
            if module.loc > top.loc or (module.loc == top.loc and module.id < top.id):
                top = module
        lines.append(f"TOP id={top.id} loc={top.loc} total={top.total}")
    return lines
