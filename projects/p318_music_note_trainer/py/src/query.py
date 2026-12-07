"""Filtering and lookup predicates over stored exercises."""


def target_pitch(note, interval):
    return (note + interval) % 12


def is_correct_answer(item, pitch):
    target = target_pitch(item.note, item.interval)
    return pitch == target


def find(store, exercise_id):
    return store.get(exercise_id)


def in_difficulty_range(item, low, high):
    return low <= item.difficulty <= high


def matching(store, low, high):
    result = []
    for item in store.values():
        if in_difficulty_range(item, low, high):
            result.append(item)
    return result


def count_matching(store, low, high):
    total = 0
    for item in store.values():
        if in_difficulty_range(item, low, high):
            total += 1
    return total
