"""Corpus container: songs, lookup, capacity and snapshot/restore."""

from parser import MAX_SONGS, MAX_WORDS


class Song:
    """One lyric document: identifier, title and normalized lines."""

    __slots__ = ("sid", "title", "lines")

    def __init__(self, sid, title, lines):
        self.sid = sid
        self.title = title
        self.lines = [list(line) for line in lines]

    def words(self):
        total = 0
        for line in self.lines:
            total += len(line)
        return total

    def flat_words(self):
        flat = []
        for line in self.lines:
            for word in line:
                flat.append(word)
        return flat

    def letters(self):
        total = 0
        for word in self.flat_words():
            for ch in word:
                if "a" <= ch <= "z":
                    total += 1
        return total

    def copy(self):
        return Song(self.sid, self.title, self.lines)


class Store:
    """Dictionary-backed corpus with a stable identifier listing."""

    def __init__(self):
        self.songs = {}

    def size(self):
        return len(self.songs)

    def has(self, sid):
        return sid in self.songs

    def get(self, sid):
        if sid not in self.songs:
            return None
        return self.songs[sid]

    def put(self, song):
        if song.sid not in self.songs and len(self.songs) >= MAX_SONGS:
            return False
        self.songs[song.sid] = song
        return True

    def remove(self, sid):
        if sid not in self.songs:
            return False
        del self.songs[sid]
        return True

    def ids(self):
        return sorted(self.songs.keys())

    def snapshot(self):
        saved = {}
        for sid, song in self.songs.items():
            saved[sid] = song.copy()
        return saved

    def restore(self, saved):
        self.songs = {}
        for sid, song in saved.items():
            self.songs[sid] = song.copy()

    def word_budget_left(self):
        return MAX_WORDS - sum(song.words() for song in self.songs.values())
