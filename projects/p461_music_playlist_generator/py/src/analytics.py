"""Library-wide integer aggregates and the STATS report line."""

from store import playlist_total, song_total


def median_duration(durations):
    if not durations:
        return 0
    values = sorted(durations)
    size = len(values)
    if size % 2 == 1:
        return values[size // 2]
    return (values[size // 2 - 1] + values[size // 2]) // 2


def top_genre(songs):
    counts = {}
    for song in songs:
        genre = song["genre"]
        counts[genre] = counts.get(genre, 0) + 1
    best = "-"
    best_count = 0
    for genre in sorted(counts):
        if counts[genre] > best_count:
            best_count = counts[genre]
            best = genre
    return best


def cmd_stats(store, args):
    if len(args) != 1:
        return "ERR ARGS"
    songs = list(store["songs"].values())
    total_energy = 0
    durations = []
    for song in songs:
        total_energy += song["energy"]
        durations.append(song["dur"])
    mean_energy = 0
    if songs:
        mean_energy = total_energy // len(songs)
    median = median_duration(durations)
    genre = top_genre(songs)
    return (
        f"STATS songs={song_total(store)} playlists={playlist_total(store)} "
        f"mean_energy={mean_energy} median_dur={median} top_genre={genre}"
    )
