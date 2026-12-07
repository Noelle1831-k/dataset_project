"""In-memory exercise store and entity accessors."""


class Exercise:
    def __init__(self, exercise_id, note, interval, difficulty):
        self.id = exercise_id
        self.note = note
        self.interval = interval
        self.difficulty = difficulty
        self.attempts = 0
        self.correct = 0

    def target(self):
        return (self.note + self.interval) % 12


class Store:
    def __init__(self):
        self.items = {}

    def add(self, exercise):
        if exercise.id in self.items:
            return False
        self.items[exercise.id] = exercise
        return True

    def get(self, exercise_id):
        return self.items.get(exercise_id)

    def has(self, exercise_id):
        return exercise_id in self.items

    def remove(self, exercise_id):
        if exercise_id not in self.items:
            return None
        return self.items.pop(exercise_id)

    def values(self):
        return list(self.items.values())

    def size(self):
        return len(self.items)
