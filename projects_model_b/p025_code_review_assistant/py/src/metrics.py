from domain import WEIGHTS


def median(values):
    if not values:
        return 0
    values = sorted(values)
    middle = len(values) // 2
    if len(values) % 2:
        return values[middle]
    return (values[middle - 1] + values[middle]) // 2


def percentile90(values):
    if not values:
        return 0
    ordered = sorted(values)
    rank = (90 * len(ordered) + 99) // 100
    return ordered[rank - 1]


def summarize(registry, revision):
    values = [WEIGHTS[record.severity] for record in registry.issues.values()]
    return {
        "files": len(registry.files),
        "issues": len(values),
        "risk": sum(values),
        "median": median(values),
        "p90": percentile90(values),
        "critical": sum(1 for value in values if value == 90),
        "rev": revision,
    }


def render_summary(summary):
    return (
        f"REPORT files={summary['files']} issues={summary['issues']} risk={summary['risk']} "
        f"median={summary['median']} p90={summary['p90']} critical={summary['critical']} rev={summary['rev']}"
    )


def render_inspect(record):
    return (
        f"ISSUE {record.issue_id} file={record.file_id} rule={record.rule} "
        f"severity={record.severity} line={record.line} weight={WEIGHTS[record.severity]}"
    )
