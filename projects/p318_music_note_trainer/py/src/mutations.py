"""State-changing commands and their invariants."""

from store import Exercise
import history
import query


def add_exercise(store, undo_log, exercise_id, note, interval, difficulty):
    item = Exercise(exercise_id, note, interval, difficulty)
    if not store.add(item):
        return "ERR DUP_ID"
    history.record_add(undo_log, exercise_id)
    return "OK ADD %d" % exercise_id


def answer_exercise(store, undo_log, exercise_id, pitch):
    item = store.get(exercise_id)
    if item is None:
        return "ERR MISSING"
    history.record_answer(undo_log, item)
    item.attempts += 1
    correct = query.is_correct_answer(item, pitch)
    if correct:
        item.correct += 1
    status = "CORRECT" if correct else "WRONG"
    return "OK ANSWER %d %s %d %d" % (exercise_id, status, item.attempts, item.correct)


def update_exercise(store, undo_log, exercise_id, note, interval, difficulty):
    item = store.get(exercise_id)
    if item is None:
        return "ERR MISSING"
    history.record_update(undo_log, item)
    item.note = note
    item.interval = interval
    item.difficulty = difficulty
    return "OK UPDATE %d" % exercise_id


def delete_exercise(store, undo_log, exercise_id):
    item = store.get(exercise_id)
    if item is None:
        return "ERR MISSING"
    history.record_delete(undo_log, item)
    store.remove(exercise_id)
    return "OK DELETE %d" % exercise_id
