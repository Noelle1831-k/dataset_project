"""Deterministic word-frequency collection and top-K ordering."""


def collect(song):
    counts = {}
    for line in song.lines:
        for word in line.split():
            counts[word] = counts.get(word, 0) + 1
    return counts


def total_words(song):
    total = 0
    for line in song.lines:
        total += len(line.split())
    return total


def ordered_pairs(song):
    ranked = list(collect(song).items())
    ranked.sort(key=lambda pair: (-pair[1], pair[0]))
    return ranked


def top_words(song, limit):
    ranked = ordered_pairs(song)
    if limit < 0:
        limit = 0
    return ranked[:limit]
