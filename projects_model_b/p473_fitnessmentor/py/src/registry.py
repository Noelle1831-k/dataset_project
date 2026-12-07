"""Indexed repositories for profiles and exercises with aggregate counters."""

from domain import clone_profile


class Registry:
    """Mutable in-memory repository used by every domain operation."""

    def __init__(self):
        self.profiles = {}
        self.exercises = {}

    def get_profile(self, user):
        """Look up one profile by its primary key."""
        return self.profiles.get(user)

    def upsert_profile(self, profile):
        """Insert or replace a profile under its identifier."""
        self.profiles[profile.user] = profile

    def remove_profile(self, user):
        """Remove a profile if it exists and report whether it was present."""
        return self.profiles.pop(user, None) is not None

    def add_exercise(self, exercise):
        """Append an exercise to the ordered library index."""
        self.exercises[exercise.ex] = exercise

    def get_exercise(self, ex):
        """Look up one exercise by its identifier."""
        return self.exercises.get(ex)

    def truncate_exercises(self, count):
        """Restore the library to the first count insertion-ordered entries."""
        ordered = list(self.exercises.values())[:count]
        self.exercises = {}
        for exercise in ordered:
            self.add_exercise(exercise)

    def profile_count(self):
        """Return the number of registered profiles."""
        return len(self.profiles)

    def exercise_count(self):
        """Return the number of available exercises."""
        return len(self.exercises)

    def ordered_profiles(self):
        """Return profiles sorted by identifier for stable traversal."""
        return [self.profiles[key] for key in sorted(self.profiles)]

    def profile_snapshot(self, user):
        """Clone a profile, preserving absent state as None."""
        return clone_profile(self.get_profile(user))
