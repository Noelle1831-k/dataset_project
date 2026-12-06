"""Integer aggregate statistics and report formatting."""

from query import scene_words, quiz_points, total_words
from ranking import readiness


def word_median(words):
    count = len(words)
    if count == 0:
        return 0
    if count % 2 == 1:
        return words[count // 2]
    left = words[count // 2 - 1]
    right = words[count // 2]
    return (left + right) // 2


def stats_line(story):
    words = sorted(scene_words(story))
    count = len(words)
    total = total_words(story)
    mean = total // count if count > 0 else 0
    median = word_median(words)
    low = words[0] if count > 0 else 0
    high = words[count - 1] if count > 0 else 0
    quiz = quiz_points(story)
    score = readiness(story)
    return "STATS " + story["id"] + " " + str(count) + " " + str(total) + " " + str(mean) + " " + \
        str(median) + " " + str(low) + " " + str(high) + " " + str(quiz) + " " + str(score)
