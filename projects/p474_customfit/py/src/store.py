"""Entity containers and index helpers shared by all protocol handlers."""


class Store:
    def __init__(self):
        self.profiles = {}
        self.exercises = {}
        self.logs = []
        self.history = []

    def profile_count(self):
        return len(self.profiles)

    def exercise_count(self):
        return len(self.exercises)

    def session_count(self):
        return len(self.logs)


def make_store():
    return Store()


def find_profile(store, uid):
    return store.profiles.get(uid)


def find_exercise(store, eid):
    return store.exercises.get(eid)


def require_profile(store, uid):
    profile = find_profile(store, uid)
    if profile is None:
        return None, "USER_NOT_FOUND"
    return profile, None


def require_exercise(store, eid):
    exercise = find_exercise(store, eid)
    if exercise is None:
        return None, "EXERCISE_NOT_FOUND"
    return exercise, None


def put_profile(store, uid, profile):
    store.profiles[uid] = profile


def remove_profile(store, uid):
    if uid in store.profiles:
        del store.profiles[uid]
        return True
    return False


def put_exercise(store, exercise):
    store.exercises[exercise["eid"]] = exercise


def remove_exercise(store, eid):
    if eid in store.exercises:
        del store.exercises[eid]
        return True
    return False


def all_exercises(store):
    return list(store.exercises.values())


def append_log(store, log):
    store.logs.append(log)


def remove_matching_log(store, wanted):
    index = len(store.logs) - 1
    while index >= 0:
        entry = store.logs[index]
        if (
            entry["uid"] == wanted["uid"]
            and entry["eid"] == wanted["eid"]
            and entry["day"] == wanted["day"]
            and entry["minutes"] == wanted["minutes"]
        ):
            del store.logs[index]
            return True
        index -= 1
    return False
