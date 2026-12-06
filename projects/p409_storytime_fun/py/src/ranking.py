"""Deterministic readiness scoring and top-K ranking."""

from parser import CHARACTERS
from query import quiz_points, theme_points, total_words


def readiness(story):
    words = total_words(story)
    themes = theme_points(story)
    chars = 0
    for scene in story["scenes"].values():
        chars += CHARACTERS[scene["character"]]
    quiz = quiz_points(story)
    span = story["age_max"] - story["age_min"]
    raw = words // 20 + themes * 2 + chars * 3 + quiz * 2 + span * 2
    if raw > 100:
        return 100
    return raw


def rank_stories(state, limit):
    rows = []
    for story in state["stories"].values():
        rows.append({
            "id": story["id"],
            "score": readiness(story),
            "words": total_words(story),
        })
    rows.sort(key=lambda r: (-r["score"], -r["words"], r["id"]))
    return rows[:limit]
