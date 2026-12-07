"""Indexed song repository with snapshot support for rollback."""

from domain import Song


class Registry:
    """Dictionary-backed song store keyed by song id."""

    def __init__(self):
        self.songs = {}

    def add(self, song):
        if song.sid in self.songs:
            raise ValueError("DUP_ID")
        self.songs[song.sid] = song

    def get(self, sid):
        return self.songs.get(sid)

    def remove(self, sid):
        if sid not in self.songs:
            return False
        del self.songs[sid]
        return True

    def count(self):
        return len(self.songs)

    def ids(self):
        """Stable id ordering, independent of insertion order."""
        return sorted(self.songs.keys())

    def snapshot(self):
        """Fully detached copy of every song in the repository."""
        clone = Registry()
        for sid in self.ids():
            clone.songs[sid] = self.songs[sid].copy()
        return clone

    def restore(self, other):
        """Adopt the state held by a journal snapshot."""
        self.songs = other.songs
        return self.count()
