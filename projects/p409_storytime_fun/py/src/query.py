"""Filtering, scene scans and word/quiz aggregation helpers."""

from parser import THEMES


def scene_words(story):
    words = []
    for scene in story["scenes"].values():
        words.append(scene["words"])
    return words


def total_words(story):
    total = 0
    for scene in story["scenes"].values():
        total += scene["words"]
    return total


def quiz_points(story):
    points = 0
    for scene in story["scenes"].values():
        points += scene["qcount"] * scene["difficulty"]
    return points


def theme_points(story):
    points = 0
    for scene in story["scenes"].values():
        points += THEMES[scene["theme"]]
    return points


def find_scenes(state, theme, min_words):
    matches = []
    for story in state["stories"].values():
        for scene in story["scenes"].values():
            if scene["theme"] == theme and scene["words"] >= min_words:
                matches.append({
                    "story": story["id"],
                    "scene": scene["id"],
                    "words": scene["words"],
                })
    matches.sort(key=lambda m: (-m["words"], m["story"], m["scene"]))
    return matches


def stories_with_theme(state, theme):
    found = []
    for story in state["stories"].values():
        for scene in story["scenes"].values():
            if scene["theme"] == theme:
                found.append(story["id"])
                break
    found.sort()
    return found
