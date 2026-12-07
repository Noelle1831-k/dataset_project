"""In-memory profile repository with snapshot and restore support."""

MAX_PROFILES = 200
MAX_HISTORY = 64


class Store:
    def __init__(self):
        self.profiles = {}

    def count(self):
        return len(self.profiles)

    def exists(self, profile_id):
        return profile_id in self.profiles

    def get(self, profile_id):
        return self.profiles.get(profile_id)

    def all_profiles(self):
        keys = sorted(self.profiles.keys())
        return [self.profiles[key] for key in keys]

    def put(self, profile):
        self.profiles[profile["id"]] = profile

    def remove(self, profile_id):
        if profile_id in self.profiles:
            del self.profiles[profile_id]
            return True
        return False

    def snapshot(self):
        state = {}
        for key, profile in self.profiles.items():
            state[key] = {
                "id": profile["id"],
                "name": profile["name"],
                "age": profile["age"],
                "city": profile["city"],
                "interests": list(profile["interests"]),
            }
        return state

    def restore(self, state):
        self.profiles = {}
        for key, profile in state.items():
            self.profiles[key] = {
                "id": profile["id"],
                "name": profile["name"],
                "age": profile["age"],
                "city": profile["city"],
                "interests": list(profile["interests"]),
            }
