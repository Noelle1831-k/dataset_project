"""Indexed entity repository with snapshot support."""

from domain import Exercise, Enrollment, Session


class Registry:
    """In-memory catalog, enrollments and session store."""

    def __init__(self):
        self.exercises = {}
        self.plans = {}
        self.sessions = {}
        self.total_sessions = 0

    def add_exercise(self, exercise):
        self.exercises[exercise.ex_id] = exercise

    def get_exercise(self, ex_id):
        return self.exercises.get(ex_id)

    def add_plan(self, plan):
        self.plans[plan.patient] = plan

    def get_plan(self, patient):
        return self.plans.get(patient)

    def add_session(self, session):
        bucket = self.sessions.get(session.patient)
        if bucket is None:
            bucket = []
            self.sessions[session.patient] = bucket
        bucket.append(session)
        self.total_sessions += 1

    def sessions_for(self, patient):
        return self.sessions.get(patient, [])

    def patient_count(self):
        return len(self.plans)

    def exercise_count(self):
        return len(self.exercises)

    def snapshot(self):
        """Return an independent copy suitable for journal playback."""
        exercises = {key: value.clone() for key, value in self.exercises.items()}
        plans = {key: value.clone() for key, value in self.plans.items()}
        sessions = {}
        for key, values in self.sessions.items():
            sessions[key] = [item.clone() for item in values]
        return {
            "exercises": exercises,
            "plans": plans,
            "sessions": sessions,
            "total_sessions": self.total_sessions,
        }

    def restore(self, frame):
        """Replace live state with a previously recorded frame."""
        self.exercises = {}
        for key, value in frame["exercises"].items():
            self.exercises[key] = value.clone()
        self.plans = {}
        for key, value in frame["plans"].items():
            self.plans[key] = value.clone()
        self.sessions = {}
        for key, values in frame["sessions"].items():
            self.sessions[key] = [item.clone() for item in values]
        self.total_sessions = frame["total_sessions"]
