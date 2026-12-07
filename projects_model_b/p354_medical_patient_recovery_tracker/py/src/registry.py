"""Indexed patient repository with insertion-order and status aggregates."""

from domain import STATUSES


class Registry:
    """Ordered id-indexed store; iteration follows registration order."""

    def __init__(self):
        self.patients = {}
        self.order = []
        self.status_counts = {status: 0 for status in STATUSES}

    def size(self):
        return len(self.order)

    def exists(self, pid):
        return pid in self.patients

    def get(self, pid):
        return self.patients.get(pid)

    def require(self, pid):
        patient = self.patients.get(pid)
        if patient is None:
            raise KeyError(pid)
        return patient

    def insert(self, patient):
        """Insert a new patient, updating both indexes."""
        self.patients[patient.pid] = patient
        self.order.append(patient.pid)
        self.status_counts[patient.status] += 1
        return patient

    def restore(self, snapshot):
        """Replace a patient in place with a cloned snapshot copy."""
        patient = snapshot.clone()
        self.patients[patient.pid] = patient
        return patient

    def retally(self):
        """Recompute status counters from live entities."""
        counts = {status: 0 for status in STATUSES}
        for pid in self.order:
            counts[self.patients[pid].status] += 1
        self.status_counts = counts
        return counts

    def mark_status(self, old_status, new_status):
        """Adjust counters for one legal transition."""
        if old_status in self.status_counts:
            self.status_counts[old_status] -= 1
        if new_status in self.status_counts:
            self.status_counts[new_status] += 1
        return self.status_counts

    def scan(self):
        """Yield patients in registration order, skipping stale ids."""
        for pid in self.order:
            patient = self.patients.get(pid)
            if patient is not None:
                yield patient

    def ids(self):
        return list(self.order)

    def remove(self, pid):
        """Detach a patient entirely from both indexes."""
        if pid not in self.patients:
            return None
        patient = self.patients.pop(pid)
        self.order = [item for item in self.order if item != pid]
        self.status_counts[patient.status] -= 1
        return patient

    def reinsert_at(self, index, patient):
        """Re-attach a patient at a remembered registration position."""
        self.patients[patient.pid] = patient
        position = index if 0 <= index <= len(self.order) else len(self.order)
        self.order.insert(position, patient.pid)
        self.status_counts[patient.status] += 1
        return patient

    def index_of(self, pid):
        for position, item in enumerate(self.order):
            if item == pid:
                return position
        return -1
