"""Predicate filtering, deterministic ranking, and graph traversal."""

from collections import deque


def filter_notes(registry, tag, min_score):
    """Select notes by tag (or all) and inclusive score floor."""
    selected = []
    for note in registry.notes.values():
        if tag != "all" and note.tag != tag:
            continue
        if note.score < min_score:
            continue
        selected.append(note)
    return selected


def rank_notes(notes):
    """Sort by descending score, then ascending note id."""
    return sorted(notes, key=lambda note: (-note.score, note.note_id))


def top_notes(notes, limit):
    """Return the leading ranked notes, capped by limit."""
    return rank_notes(notes)[:limit]


def traverse(registry, start, depth):
    """Breadth-first neighborhood with deterministic per-level ordering."""
    levels = {0: [start]}
    visited = {start}
    frontier = [start]
    distance = 1
    while distance <= depth and frontier:
        discovered = set()
        for current in frontier:
            for neighbor in registry.neighbors(current):
                if neighbor not in visited:
                    discovered.add(neighbor)
        if not discovered:
            break
        visited.update(discovered)
        levels[distance] = sorted(discovered)
        frontier = levels[distance]
        distance += 1

    edge_count = 0
    for note_id in visited:
        for neighbor in registry.neighbors(note_id):
            if neighbor in visited:
                edge_count += 1
    edge_count //= 2
    ordered_levels = [(level, levels[level]) for level in sorted(levels)]
    return len(visited), edge_count, ordered_levels
