"""Predicate scans, range filters and stable listing output."""


def eligible(store, min_sev):
    rows = []
    for vid in store.vuln_ids():
        vuln = store.vuln(vid)
        if vuln.severity >= min_sev:
            rows.append(vuln)
    return rows


def open_findings(store):
    rows = []
    for vid in store.vuln_ids():
        vuln = store.vuln(vid)
        if vuln.patched == 0:
            rows.append(vuln)
    return rows


def asset_findings(store, aid, only_open):
    rows = []
    for vid in store.vuln_ids():
        vuln = store.vuln(vid)
        if vuln.aid != aid:
            continue
        if only_open and vuln.patched == 1:
            continue
        rows.append(vuln)
    return rows


def list_findings(store, min_sev):
    rows = eligible(store, min_sev)
    lines = []
    for vuln in rows:
        text = "VULN %s %s %d %d %d" % (
            vuln.vid,
            vuln.aid,
            vuln.severity,
            vuln.score_bp,
            vuln.patched,
        )
        lines.append(text)
    lines.append("END %d" % len(rows))
    return lines
