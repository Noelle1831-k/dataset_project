"""Inverse-operation history used by the UNDO command."""

from store import Exercise

KIND_ADD = 1
KIND_ANSWER = 2
KIND_UPDATE = 3
KIND_DELETE = 4


def record_add(history, exercise_id):
    history.append((KIND_ADD, exercise_id, 0, 0, 0, 0, 0))


def record_answer(history, item):
    history.append((KIND_ANSWER, item.id, 0, 0, 0, item.attempts, item.correct))


def record_update(history, item):
    history.append((KIND_UPDATE, item.id, item.note, item.interval,
                    item.difficulty, item.attempts, item.correct))


def record_delete(history, item):
    history.append((KIND_DELETE, item.id, item.note, item.interval,
                    item.difficulty, item.attempts, item.correct))


def undo(store, history):
    if not history:
        return False
    kind, exercise_id, note, interval, difficulty, attempts, correct = history.pop()
    if kind == KIND_ADD:
        store.remove(exercise_id)
    elif kind == KIND_ANSWER:
        item = store.get(exercise_id)
        if item is not None:
            item.attempts = attempts
            item.correct = correct
    elif kind == KIND_UPDATE:
        item = store.get(exercise_id)
        if item is not None:
            item.note = note
            item.interval = interval
            item.difficulty = difficulty
            item.attempts = attempts
            item.correct = correct
    else:
        restored = Exercise(exercise_id, note, interval, difficulty)
        restored.attempts = attempts
        restored.correct = correct
        store.add(restored)
    return True
