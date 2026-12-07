"""Note expansion scans plus predicate filtering over stored scales."""

from parser import note_name, parse_int, valid_id, MIN_OCTAVES, MAX_OCTAVES


def expand_notes(scale, octaves):
    """Stack the pattern over successive octaves, dropping out-of-range MIDI."""
    base = 60 + scale.root
    notes = []
    octave = 0
    while octave < octaves:
        shift = 12 * octave
        for offset in scale.pattern:
            midi = base + shift + offset
            if midi > 127:
                continue
            if midi < 0:
                continue
            notes.append(midi)
        octave += 1
    return notes


def filter_by_root(scales, root):
    """Predicate match: keep only scales whose tonic equals `root`."""
    if root is None:
        return list(scales)
    kept = []
    for scale in scales:
        if scale.root == root:
            kept.append(scale)
    return kept


def cmd_notes(store, tokens):
    if len(tokens) != 3:
        return "ERR ARG"
    scale_id = tokens[1]
    if not valid_id(scale_id):
        return "ERR ID"
    scale = store.get(scale_id)
    if scale is None:
        return "ERR NOENT"
    parsed, octaves = parse_int(tokens[2])
    if not parsed:
        return "ERR ARG"
    if octaves < MIN_OCTAVES or octaves > MAX_OCTAVES:
        return "ERR ARG"
    notes = expand_notes(scale, octaves)
    pieces = ["NOTES", scale_id, str(len(notes))]
    for midi in notes:
        pieces.append(str(midi) + ":" + note_name(midi))
    return " ".join(pieces)
