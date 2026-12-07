"""Transaction history snapshots and exact rollback replay."""

from collections import deque
from lexer import Fault

MAX_JOURNAL = 512


class Action:
    """A single successful mutation and the state immediately before it."""

    def __init__(self, kind, car_id, previous, result_count):
        self.kind = kind
        self.car_id = car_id
        self.previous = previous
        self.result_count = result_count


class JournalLog:
    """Bounded undo log; oldest entries are discarded once capacity is reached."""

    def __init__(self):
        self._actions = deque(maxlen=MAX_JOURNAL)

    def record(self, kind, car_id, previous, result_count):
        self._actions.append(Action(kind, car_id, previous, result_count))

    def remaining(self):
        return len(self._actions)

    def rollback(self, steps, repository):
        if steps < 1 or steps > len(self._actions):
            raise Fault("ROLLBACK")
        for _ in range(steps):
            action = self._actions.pop()
            if action.previous is None:
                repository.remove(action.car_id)
            else:
                repository.restore(action.previous)
            repository.truncate_results(action.result_count)
        return ["OK ROLLBACK steps=%d remaining=%d" % (steps, len(self._actions))]
