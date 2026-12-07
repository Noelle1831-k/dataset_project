"""In-memory entity containers and lookup indexes."""


class Store:
    """All mutable assistant state lives in this container."""

    def __init__(self):
        self.exercises = {}
        self.prescriptions = {}
        self.history = []

    def find_exercise(self, exercise_id):
        """Return a library entry by integer id or None."""
        return self.exercises.get(exercise_id)

    def insert_exercise(self, exercise):
        """Insert a validated exercise record."""
        self.exercises[exercise["id"]] = exercise

    def remove_exercise(self, exercise_id):
        """Remove a library entry if present."""
        return self.exercises.pop(exercise_id, None)

    def find_prescription(self, patient, exercise_id):
        """Look up one patient-to-exercise assignment."""
        bucket = self.prescriptions.get(patient)
        if bucket is None:
            return None
        return bucket.get(exercise_id)

    def insert_prescription(self, patient, record):
        """Create a patient bucket on demand and add a prescription."""
        if patient not in self.prescriptions:
            self.prescriptions[patient] = {}
        self.prescriptions[patient][record["exercise_id"]] = record

    def remove_prescription(self, patient, exercise_id):
        """Delete a single prescription and prune empty patient buckets."""
        bucket = self.prescriptions.get(patient)
        if bucket is None or exercise_id not in bucket:
            return None
        record = bucket.pop(exercise_id)
        if len(bucket) == 0:
            del self.prescriptions[patient]
        return record

    def patient_prescriptions(self, patient):
        """Return the prescription dictionary for a patient."""
        return self.prescriptions.get(patient, {})

    def patient_count(self):
        """Count patients that currently own at least one prescription."""
        total = 0
        for patient in self.prescriptions:
            if len(self.prescriptions[patient]) > 0:
                total += 1
        return total

    def session_count(self):
        """Aggregate completion sessions across all prescriptions."""
        total = 0
        for bucket in self.prescriptions.values():
            for record in bucket.values():
                total += record["sessions"]
        return total
