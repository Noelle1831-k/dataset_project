"""Deterministic chord-template scoring, tie-breaking, and timeline ordering."""

from parser import QUALITIES, is_identifier, parse_pitch_classes, quality_index
from store import chord_start, find_song

TEMPLATES = {
    "maj": (0, 4, 7),
    "min": (0, 3, 7),
    "dim": (0, 3, 6),
    "aug": (0, 4, 8),
    "sus4": (0, 5, 7),
    "dom7": (0, 4, 7, 10),
    "min7": (0, 3, 7, 10),
    "maj7": (0, 4, 7, 11),
}


def score_candidate(root, quality, pitches, key):
    template = TEMPLATES[quality]
    tones = []
    for interval in template:
        tones.append((root + interval) % 12)
    matched = 0
    for pitch in pitches:
        if pitch in tones:
            matched += 1
    missing = len(tones) - matched
    extra = len(pitches) - matched
    score = matched * 100 - missing * 35 - extra * 20
    if root == key:
        score += 30
    elif root == (key + 7) % 12:
        score += 12
    return {
        "root": root,
        "quality": quality,
        "score": score,
        "matched": matched,
        "missing": missing,
    }


def rank_candidates(pitches, key):
    rows = []
    for root in range(12):
        for quality in QUALITIES:
            rows.append(score_candidate(root, quality, pitches, key))
    rows.sort(key=lambda row: (
        -row["score"],
        row["missing"],
        abs(row["root"] - key),
        row["root"],
        quality_index(row["quality"]),
    ))
    return rows


def ordered_chords(song):
    rows = []
    for position, chord in enumerate(song["chords"], 1):
        rows.append((position, chord_start(song, position), chord))
    rows.sort(key=lambda row: (
        row[1], row[2]["root"], quality_index(row[2]["quality"]), row[0]
    ))
    return rows


def cmd_detect(store, args):
    if len(args) != 2:
        return "ERR ARGS"
    song_id, pitch_token = args
    if not is_identifier(song_id):
        return "ERR ID"
    pitches = parse_pitch_classes(pitch_token)
    if pitches is None:
        return "ERR PCS"
    song = find_song(store, song_id)
    if song is None:
        return "ERR NO_SONG"
    rows = rank_candidates(pitches, song["key"])
    lines = []
    for index in range(3):
        row = rows[index]
        label = "BEST" if index == 0 else "ALT"
        lines.append("{} {} {} {} {}".format(
            label, row["root"], row["quality"], row["score"], row["matched"]
        ))
    lines.append("DETECT_END")
    return "\n".join(lines)
