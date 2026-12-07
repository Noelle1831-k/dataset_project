"""Domain entity and invariant helpers."""
MIN_SEV = 0
MAX_SEV = 100
DAY_MIN = 1
DAY_MAX = 366
JOURNAL_MAX = 100
LEADER_MAX = 10

class Record:
    __slots__ = ("rid", "symptom", "severity", "day", "revisions")
    def __init__(self, rid, symptom, severity, day):
        self.rid = rid
        self.symptom = symptom
        self.severity = severity
        self.day = day
        self.revisions = 1

def clone_record(record):
    copy = Record(record.rid, record.symptom, record.severity, record.day)
    copy.revisions = record.revisions
    return copy

def valid_record(record):
    return (record.rid is not None and record.symptom is not None
            and MIN_SEV <= record.severity <= MAX_SEV
            and DAY_MIN <= record.day <= DAY_MAX)

def adjust_severity(record, severity):
    if severity is None or not MIN_SEV <= severity <= MAX_SEV:
        return False
    record.severity = severity
    record.revisions += 1
    return True
