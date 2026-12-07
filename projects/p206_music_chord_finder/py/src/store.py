"""Song/chord containers, indexing, and timeline helpers."""

MAX_SONGS = 50
MAX_CHORDS = 128


def create_store():
    return {"songs": [], "history": []}


def create_song(song_id, key, tempo):
    return {"id": song_id, "key": key, "tempo": tempo, "chords": []}


def find_song(store, song_id):
    for song in store["songs"]:
        if song["id"] == song_id:
            return song
    return None


def song_count(store):
    return len(store["songs"])


def append_chord(song, root, quality, beats):
    chord = {"root": root, "quality": quality, "beats": beats}
    song["chords"].append(chord)
    position = len(song["chords"])
    return position, chord_start(song, position)


def remove_chord(song, position):
    if position < 1 or position > len(song["chords"]):
        return None
    return song["chords"].pop(position - 1)


def insert_chord(song, position, chord):
    if position < 1 or position > len(song["chords"]) + 1:
        return False
    song["chords"].insert(position - 1, dict(chord))
    return True


def chord_start(song, position):
    total = 1
    index = 1
    while index < position and index <= len(song["chords"]):
        total += song["chords"][index - 1]["beats"]
        index += 1
    return total


def total_beats(song):
    total = 0
    for chord in song["chords"]:
        total += chord["beats"]
    return total


def distinct_root_count(song):
    roots = set()
    for chord in song["chords"]:
        roots.add(chord["root"])
    return len(roots)


def find_position(song, position):
    if position < 1 or position > len(song["chords"]):
        return None
    return song["chords"][position - 1]
