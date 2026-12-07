"""Integer-only song aggregates and report formatting."""

from parser import is_identifier
from store import distinct_root_count, find_song, total_beats


def root_frequencies(song):
    counts = {}
    for chord in song["chords"]:
        root = chord["root"]
        counts[root] = counts.get(root, 0) + 1
    return counts


def most_common_root(song):
    counts = root_frequencies(song)
    best_root = -1
    best_count = 0
    for root in sorted(counts):
        if counts[root] > best_count:
            best_count = counts[root]
            best_root = root
    return best_root


def quality_families(song):
    major = 0
    minor = 0
    for chord in song["chords"]:
        quality = chord["quality"]
        if quality == "maj" or quality == "maj7":
            major += 1
        elif quality == "min" or quality == "min7":
            minor += 1
    return major, minor


def cmd_stats(store, args):
    if len(args) != 1:
        return "ERR ARGS"
    song_id = args[0]
    if not is_identifier(song_id):
        return "ERR ID"
    song = find_song(store, song_id)
    if song is None:
        return "ERR NO_SONG"
    count = len(song["chords"])
    beats = total_beats(song)
    roots = distinct_root_count(song)
    major, minor = quality_families(song)
    mean_beats = beats // count if count > 0 else 0
    common = most_common_root(song)
    return (
        "STATS {} key={} tempo={} chords={} beats={} roots={} major={} "
        "minor={} avg={} common={}"
    ).format(
        song_id, song["key"], song["tempo"], count, beats, roots,
        major, minor, mean_beats, common
    )
