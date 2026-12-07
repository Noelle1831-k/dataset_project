"""Indexed song repository with simple deterministic aggregate helpers."""


class Registry:
    """A primary-key map; order-sensitive listing is supplied by callers."""

    def __init__(self):
        self._songs = {}

    def put(self, song):
        """Insert or replace a song and return the previous value."""
        previous = self._songs.get(song.id)
        self._songs[song.id] = song
        return previous

    def get(self, song_id):
        """Lookup by identifier, returning None when absent."""
        return self._songs.get(song_id)

    def remove(self, song_id):
        """Delete a song and return it for journal compensation."""
        return self._songs.pop(song_id, None)

    def contains(self, song_id):
        """Membership helper used before duplicate-sensitive inserts."""
        return song_id in self._songs

    def all_songs(self):
        """Return a stable identifier-ordered copy of the catalog."""
        return [self._songs[key] for key in sorted(self._songs)]

    def size(self):
        """Current number of indexed songs."""
        return len(self._songs)

    def totals(self):
        """Aggregate duration and rating without floating point."""
        duration = 0
        rating = 0
        for song in self._songs.values():
            duration += song.duration
            rating += song.rating
        return duration, rating
