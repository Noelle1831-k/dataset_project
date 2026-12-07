"""Indexed song repository with capacity accounting."""


class Registry:
    """Primary id-indexed store for lyric records."""

    def __init__(self, capacity=256):
        self.capacity = capacity
        self.songs = {}

    def get(self, sid):
        """Look up a song by id, returning None when absent."""
        return self.songs.get(sid)

    def has(self, sid):
        return sid in self.songs

    def put(self, song):
        """Insert or replace a record."""
        self.songs[song.sid] = song

    def remove(self, sid):
        """Remove a record and report whether it existed."""
        if sid not in self.songs:
            return False
        del self.songs[sid]
        return True

    def count(self):
        return len(self.songs)

    def full(self):
        return len(self.songs) >= self.capacity

    def ordered(self):
        """Return records in canonical id order."""
        return [self.songs[key] for key in sorted(self.songs)]

    def genre_count(self, genre):
        """Aggregate count for a genre."""
        total = 0
        for song in self.songs.values():
            if song.genre == genre:
                total += 1
        return total
