"""In-memory condition and case containers with stable indexing."""


class Condition:
    """One knowledge-base entry."""

    def __init__(self, cond_id, name, severity, cost, symptoms):
        self.cond_id = cond_id
        self.name = name
        self.severity = severity
        self.cost = cost
        self.symptoms = list(symptoms)

    def clone(self):
        """Produce a detached snapshot used by undo records."""
        return Condition(self.cond_id, self.name, self.severity, self.cost, self.symptoms)

    def csv(self):
        """Render the canonical comma-separated symptom form."""
        return ",".join(self.symptoms)


class Case:
    """An analyzed patient encounter and its ranked candidates."""

    def __init__(self, case_id, patient, symptoms, matches):
        self.case_id = case_id
        self.patient = patient
        self.symptoms = list(symptoms)
        self.matches = list(matches)


class Store:
    """Application state with deterministic insertion-independent lookup."""

    def __init__(self):
        self.conditions = {}
        self.cases = []
        self.case_counter = 0

    def has_condition(self, cond_id):
        """Check membership without exposing dictionary internals."""
        return cond_id in self.conditions

    def get_condition(self, cond_id):
        """Return a condition or None for a missing identifier."""
        return self.conditions.get(cond_id)

    def put_condition(self, condition):
        """Insert or replace a condition object."""
        self.conditions[condition.cond_id] = condition

    def delete_condition(self, cond_id):
        """Remove and return a condition, or None when absent."""
        return self.conditions.pop(cond_id, None)

    def next_case_id(self):
        """Generate a monotonically increasing display identifier."""
        self.case_counter += 1
        return "C%04d" % self.case_counter

    def add_case(self, case):
        """Append a completed analysis case."""
        self.cases.append(case)

    def remove_case(self, case_id):
        """Remove a case while preserving order of all other cases."""
        for index, case in enumerate(self.cases):
            if case.case_id == case_id:
                del self.cases[index]
                return case
        return None
