"""Entity construction, cloning and identifier allocation."""

from algo import run_rules
from models import Entry, HistoryPoint

LANG = "py"


def next_available(entries, hint):
    cand = hint if hint >= 1 else 1
    while cand in entries:
        cand += 1
    return cand


def clone_entry(ent):
    clone = Entry(ent.id, ent.text, ent.report)
    clone.rev = ent.rev
    clone.history = [point.copy() for point in ent.history]
    return clone


def make_entry(eid, text):
    report = run_rules(text, LANG)
    return Entry(eid, text, report)


def touch_entry(ent, text):
    report = run_rules(text, LANG)
    ent.text = text
    ent.rev += 1
    ent.history.append(HistoryPoint(ent.rev, len(text), report.millis))
    ent.report = report
    return ent
