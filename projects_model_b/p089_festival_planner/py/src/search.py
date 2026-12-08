"""Predicate filtering, deterministic sorting, and top-K views."""
from domain import MAX_ARTISTS, artist_score, parse_genre
from lexer import LexError


def _validated_limit(parsed, default):
    if not parsed.has("limit"):
        return default
    return parsed.integer("limit", 1, MAX_ARTISTS)


def evaluate_lineup(repository, parsed):
    """Render a filtered lineup with a stable three-level sort."""
    sort_mode = (parsed.get("sort") or "name").lower()
    if sort_mode not in {"name", "fee", "draw", "score"}:
        raise LexError("ARG")
    genre = parse_genre(parsed.get("genre")) if parsed.has("genre") else None
    selected = [a for a in repository.artists.values() if genre is None or a.genre == genre]
    if sort_mode == "name":
        selected.sort(key=lambda a: (a.name, a.artist_id))
    elif sort_mode == "fee":
        selected.sort(key=lambda a: (a.fee, a.artist_id))
    elif sort_mode == "draw":
        selected.sort(key=lambda a: (-a.draw, a.artist_id))
    else:
        selected.sort(key=lambda a: (-artist_score(a), a.artist_id))
    limit = _validated_limit(parsed, MAX_ARTISTS)
    lines = [f"LINEUP count={len(selected)}"]
    for artist in selected[:limit]:
        lines.append(f"ROW id={artist.artist_id} name={artist.name} genre={artist.genre} "
                     f"fee={artist.fee} draw={artist.draw} status={artist.status} "
                     f"score={artist_score(artist)}")
    return lines


def evaluate_leaderboard(repository, parsed):
    """Rank active artists by efficiency, draw, then ascending ID."""
    limit = _validated_limit(parsed, 10)
    ranked = sorted(repository.active(),
                    key=lambda a: (-artist_score(a), -a.draw, a.artist_id))
    lines = [f"LEADERBOARD count={len(ranked)}"]
    for rank, artist in enumerate(ranked[:limit], 1):
        lines.append(f"RANK rank={rank} id={artist.artist_id} score={artist_score(artist)} "
                     f"draw={artist.draw} fee={artist.fee}")
    return lines
