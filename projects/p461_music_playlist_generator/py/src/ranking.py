"""Deterministic scoring, matching and insertion-sort ranking."""


def song_score(song):
    return song["energy"] * 3 + song["pop"] * 2 + song["dur"] // 60


def outranks(left, right):
    left_score = song_score(left)
    right_score = song_score(right)
    if left_score != right_score:
        return left_score > right_score
    if left["pop"] != right["pop"]:
        return left["pop"] > right["pop"]
    return left["id"] < right["id"]


def matches(song, mood, genre):
    if mood != "any" and song["mood"] != mood:
        return False
    if genre != "any" and song["genre"] != genre:
        return False
    return True


def rank_songs(songs, mood, genre):
    pool = []
    for song in songs:
        if matches(song, mood, genre):
            pool.append(song)
    index = 1
    while index < len(pool):
        current = pool[index]
        probe = index - 1
        while probe >= 0 and outranks(current, pool[probe]):
            pool[probe + 1] = pool[probe]
            probe -= 1
        pool[probe + 1] = current
        index += 1
    return pool
