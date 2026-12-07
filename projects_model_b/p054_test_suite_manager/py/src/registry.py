"""Indexed test-case repository with suite lookup and counters."""

import domain


class Registry:
    """Case-id keyed store that also keeps a suite membership index."""

    def __init__(self):
        self.cases = {}
        self.suites = {}

    def add(self, case):
        """Insert a case unless its id is already present."""
        if case.case_id in self.cases:
            return False
        self.cases[case.case_id] = case
        self.suites.setdefault(case.suite, set()).add(case.case_id)
        return True

    def get(self, case_id):
        """Look up a single case by id."""
        return self.cases.get(case_id)

    def remove(self, case_id):
        """Drop a case and prune the suite index when it empties."""
        case = self.cases.pop(case_id)
        bucket = self.suites.get(case.suite)
        if bucket is not None:
            bucket.discard(case_id)
            if not bucket:
                del self.suites[case.suite]
        return case

    def total(self):
        """Number of tracked cases."""
        return len(self.cases)

    def suite_names(self):
        """Sorted suite names present in the index."""
        return sorted(self.suites.keys())

    def suite_cases(self, suite):
        """All cases of one suite ordered by id."""
        ids = sorted(self.suites.get(suite, ()))
        return [self.cases[case_id] for case_id in ids]

    def all_cases(self):
        """All cases ordered by id for deterministic scans."""
        return [self.cases[case_id] for case_id in sorted(self.cases.keys())]

    def snapshot(self):
        """Return an immutable copy of every stored record."""
        records = {}
        for case_id in self.cases:
            records[case_id] = self.cases[case_id].record()
        return records

    def restore(self, records):
        """Replace the whole store from a snapshot."""
        self.cases = {}
        self.suites = {}
        for case_id in sorted(records.keys()):
            self.add(domain.restore_case(records[case_id]))

    def status_counts(self):
        """Aggregate every status bucket, including empty ones."""
        counts = {}
        for status in domain.STATUS_WORDS:
            counts[status] = 0
        for case in self.cases.values():
            counts[case.status] += 1
        return counts
