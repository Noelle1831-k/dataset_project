"""Filtering, listing and substring scans rendered as protocol rows."""

from store import progress_of


def list_lines(store, category):
    rows = []
    for skill in store.sorted_by_id():
        if category is not None and skill.category != category:
            continue
        rows.append(
            "L %s %s %d %d %s"
            % (skill.sid, skill.category, skill.difficulty, progress_of(skill), skill.status_name())
        )
    total = len(rows)
    rows.append("END LIST %d" % total)
    return rows


def search_lines(store, term):
    rows = []
    for skill in store.sorted_by_id():
        if term in skill.name or term in skill.category:
            rows.append("S %s %s %s" % (skill.sid, skill.name, skill.category))
    total = len(rows)
    rows.append("END SEARCH %d" % total)
    return rows


def matching_category(store, category):
    hits = []
    for skill in store.skills:
        if skill.category == category:
            hits.append(skill)
    return hits
