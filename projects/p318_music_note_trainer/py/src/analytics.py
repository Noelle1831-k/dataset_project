"""Aggregate statistics and output formatting."""

import ranking


def format_rank_row(item):
    return "%d %d %d %d %d" % (item.id, item.attempts, item.correct,
                               ranking.accuracy_bp(item), item.difficulty)


def totals(store):
    exercises = store.size()
    attempts = 0
    correct = 0
    difficulty_sum = 0
    for item in store.values():
        attempts += item.attempts
        correct += item.correct
        difficulty_sum += item.difficulty
    return exercises, attempts, correct, difficulty_sum


def stats_line(store):
    exercises, attempts, correct, difficulty_sum = totals(store)
    accuracy = 0
    if attempts > 0:
        accuracy = correct * 10000 // attempts
    avg_difficulty = 0
    if exercises > 0:
        avg_difficulty = difficulty_sum * 100 // exercises
    return ("STATS exercises=%d attempts=%d correct=%d accuracy_bp=%d "
            "avg_diff_cx=%d" % (exercises, attempts, correct, accuracy, avg_difficulty))
