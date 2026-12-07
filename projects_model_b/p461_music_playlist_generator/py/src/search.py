"""Predicate filtering, sorting, and deterministic playlist selection."""
from domain import DomainError, GENRES, MOODS
from lexer import enforce_keys, read_int, text_field

SORT_FIELDS = ("id", "bpm", "rating", "duration", "title")


def parse_filter(fields):
    """Decode optional FILTER constraints into a normalized predicate."""
    allowed = ("genre", "mood", "min_rating", "max_bpm", "sort", "order", "limit")
    enforce_keys(fields, allowed)
    predicate = {}
    if "genre" in fields:
        value = text_field(fields, "genre")
        if value not in GENRES:
            raise DomainError("BAD_ARG")
        predicate["genre"] = value
    if "mood" in fields:
        value = text_field(fields, "mood")
        if value not in MOODS:
            raise DomainError("BAD_ARG")
        predicate["mood"] = value
    if "min_rating" in fields:
        predicate["min_rating"] = read_int(fields, "min_rating", 0, 100, required=True)
    if "max_bpm" in fields:
        predicate["max_bpm"] = read_int(fields, "max_bpm", 40, 200, required=True)
    predicate["sort"] = fields.get("sort", "id")
    if predicate["sort"] not in SORT_FIELDS:
        raise DomainError("BAD_ARG")
    predicate["order"] = fields.get("order", "asc")
    if predicate["order"] not in ("asc", "desc"):
        raise DomainError("BAD_ARG")
    predicate["limit"] = read_int(fields, "limit", 1, 1000) if "limit" in fields else None
    return predicate


def matches(song, predicate):
    """Evaluate all supplied conjunctive constraints."""
    if "genre" in predicate and song.genre != predicate["genre"]:
        return False
    if "mood" in predicate and song.mood != predicate["mood"]:
        return False
    if "min_rating" in predicate and song.rating < predicate["min_rating"]:
        return False
    if "max_bpm" in predicate and song.bpm > predicate["max_bpm"]:
        return False
    return True


def run_filter(registry, fields):
    """Return a header and canonical SONG rows after filter and sort."""
    predicate = parse_filter(fields)
    songs = [song for song in registry.all_songs() if matches(song, predicate)]
    songs.sort(key=lambda song: song.id)
    songs.sort(key=lambda song: getattr(song, predicate["sort"]),
               reverse=predicate["order"] == "desc")
    if predicate["limit"] is not None:
        songs = songs[:predicate["limit"]]
    lines = ["FILTER count=%d" % len(songs)]
    lines.extend("SONG " + song.row() for song in songs)
    return lines


def playlist(registry, fields):
    """Greedily fit highest-density matching songs under an exact time budget."""
    allowed = ("mood", "genre", "minutes")
    enforce_keys(fields, allowed, ("mood", "genre", "minutes"))
    mood = text_field(fields, "mood")
    genre = text_field(fields, "genre")
    if mood != "ANY" and mood not in MOODS:
        raise DomainError("BAD_ARG")
    if genre != "ANY" and genre not in GENRES:
        raise DomainError("BAD_ARG")
    minutes = read_int(fields, "minutes", 1, 600, required=True)
    budget = minutes * 60
    candidates = []
    for song in registry.all_songs():
        if mood != "ANY" and song.mood != mood:
            continue
        if genre != "ANY" and song.genre != genre:
            continue
        density = song.score() * 1000 // song.duration
        candidates.append((density, song))
    candidates.sort(key=lambda pair: (
        -pair[0], -pair[1].score(), pair[1].duration, pair[1].id,
    ))
    chosen = []
    used = 0
    for _, song in candidates:
        if used + song.duration > budget:
            continue
        chosen.append(song)
        used += song.duration
    total_score = sum(song.score() for song in chosen)
    lines = ["PLAYLIST count=%d total_duration=%d total_score=%d" % (
        len(chosen), used, total_score,
    )]
    for rank, song in enumerate(chosen, 1):
        lines.append("PICK %d %s %s %d %d" % (
            rank, song.id, song.title, song.duration, song.score(),
        ))
    return lines
