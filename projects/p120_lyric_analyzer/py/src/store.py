"""Core song and lyric-line containers with indexed lookup."""

MAX_SONGS = 100
MAX_LINES = 128
MAX_WORDS = 64
MAX_TEXT = 1024
MAX_ID = 24
MAX_GENRE = 32


class Song:
    __slots__ = ("song_id", "genre", "lines")

    def __init__(self, song_id, genre):
        self.song_id = song_id
        self.genre = genre
        self.lines = []


class Store:
    def __init__(self):
        self.songs = {}
        self.order = []

    def find(self, song_id):
        return self.songs.get(song_id)

    def create(self, song_id, genre):
        if len(self.songs) >= MAX_SONGS:
            return None
        song = Song(song_id, genre)
        self.songs[song_id] = song
        self.order.append(song_id)
        return song

    def drop(self, song_id):
        song = self.songs.pop(song_id, None)
        if song is not None:
            self.order.remove(song_id)
        return song

    def add_line(self, song, text):
        if len(song.lines) >= MAX_LINES:
            return None
        song.lines.append(text)
        return len(song.lines)

    def line_at(self, song, index):
        if index < 0 or index >= len(song.lines):
            return None
        return song.lines[index]

    def set_line(self, song, index, text):
        if index < 0 or index >= len(song.lines):
            return False
        song.lines[index] = text
        return True

    def insert_line(self, song, index, text):
        if len(song.lines) >= MAX_LINES or index < 0 or index > len(song.lines):
            return False
        song.lines.insert(index, text)
        return True

    def delete_line(self, song, index):
        if index < 0 or index >= len(song.lines):
            return None
        return song.lines.pop(index)

    def pop_last(self, song):
        if not song.lines:
            return None
        return song.lines.pop()

    def count(self):
        return len(self.songs)
