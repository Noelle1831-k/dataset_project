"""Integer-only statistics and canonical REPORT formatting."""
from domain import DomainError, GENRES, MOODS
from lexer import enforce_keys, text_field


def read_scope(fields):
    """Decode optional REPORT scope selectors."""
    enforce_keys(fields, ("genre", "mood"))
    scope = {}
    if "genre" in fields:
        value = text_field(fields, "genre")
        if value not in GENRES:
            raise DomainError("BAD_ARG")
        scope["genre"] = value
    if "mood" in fields:
        value = text_field(fields, "mood")
        if value not in MOODS:
            raise DomainError("BAD_ARG")
        scope["mood"] = value
    return scope


def _top_name(counts):
    """Highest count, with lexicographically smallest name on a tie."""
    if not counts:
        return "none"
    return min(counts, key=lambda name: (-counts[name], name))


def calculate(registry, fields):
    """Compute count, duration, median, p90, rating mean, and modal tags."""
    scope = read_scope(fields)
    songs = []
    for song in registry.all_songs():
        if "genre" in scope and song.genre != scope["genre"]:
            continue
        if "mood" in scope and song.mood != scope["mood"]:
            continue
        songs.append(song)
    if not songs:
        raise DomainError("EMPTY")
    durations = sorted(song.duration for song in songs)
    ratings = sorted(song.rating for song in songs)
    count = len(songs)
    duration_sum = sum(durations)
    rating_sum = sum(ratings)
    mean_duration = duration_sum // count
    avg_rating = rating_sum // count
    if count % 2 == 1:
        median_duration = durations[count // 2]
    else:
        median_duration = (durations[count // 2 - 1] + durations[count // 2]) // 2
    p90_index = (9 * count + 9) // 10 - 1
    p90_rating = ratings[p90_index]
    outliers = 0
    for value in ratings:
        if value > avg_rating + 15:
            outliers += 1
    genre_counts = {}
    mood_counts = {}
    for song in songs:
        genre_counts[song.genre] = genre_counts.get(song.genre, 0) + 1
        mood_counts[song.mood] = mood_counts.get(song.mood, 0) + 1
    return (
        "REPORT count=%d duration=%d mean_duration=%d median_duration=%d "
        "p90_rating=%d avg_rating=%d outliers=%d top_genre=%s top_mood=%s"
    ) % (
        count, duration_sum, mean_duration, median_duration, p90_rating,
        avg_rating, outliers, _top_name(genre_counts), _top_name(mood_counts),
    )
