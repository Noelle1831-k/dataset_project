from parser import mode_name, root_name


def track_line(track):
    return "TRACK {} {} {} {} {} {} {} {}".format(
        track.id,
        root_name(track.root),
        mode_name(track.mode),
        track.tempo,
        track.level,
        track.note_count(),
        track.harmony_count(),
        track.score,
    )


def all_tracks(store):
    ordered = sorted(store.tracks, key=lambda track: track.id)
    lines = [track_line(track) for track in ordered]
    lines.append("TOTAL {}".format(len(ordered)))
    return lines


def filter_tracks(store, minimum):
    selected = []
    for track in store.tracks:
        if track.level >= minimum:
            selected.append(track)
    selected.sort(key=lambda track: track.id)
    lines = [track_line(track) for track in selected]
    lines.append("TOTAL {}".format(len(selected)))
    return lines


def show_track(store, track_id):
    track = store.find(track_id)
    if track is None:
        return None
    lines = [track_line(track)]
    lines.append("NOTES {}".format(track.note_summary()))
    lines.append("HARMONY {}".format(track.harmony_summary()))
    lines.append("END")
    return lines
