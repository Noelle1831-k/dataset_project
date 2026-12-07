from parser import in_scale, root_name, mode_name
from store import Event, Track


def interval_for(mode, style):
    if style == 0:
        return 4 if mode == 0 else 3
    if style == 1:
        return 7
    if style == 2:
        return 9 if mode == 0 else 8
    return 12


def longest_run(notes):
    if not notes:
        return 0
    best = 1
    current = 1
    for index in range(1, len(notes)):
        if notes[index].pitch >= notes[index - 1].pitch:
            current += 1
        else:
            current = 1
        if current > best:
            best = current
    return best


def add_track(store, track_id, root, mode, tempo, level):
    if tempo < 30 or tempo > 240:
        return "ERR TEMPO"
    if level < 0 or level > 100:
        return "ERR LEVEL"
    if store.find(track_id) is not None:
        return "ERR EXISTS"
    store.append(Track(track_id, root, mode, tempo, level))
    return None


def add_note(store, track_id, pitch, duration):
    track = store.find(track_id)
    if track is None:
        return "ERR NOT_FOUND"
    if len(track.notes) >= 128:
        return "ERR CAPACITY"
    track.notes.append(Event(pitch, duration, len(track.notes)))
    return None


def update_track(store, track_id, field, value):
    track = store.find(track_id)
    if track is None:
        return "ERR NOT_FOUND"
    if field == 0:
        if value < 30 or value > 240:
            return "ERR TEMPO"
        track.tempo = value
    elif field == 1:
        if value < 0 or value > 100:
            return "ERR LEVEL"
        track.level = value
        track.clear_harmony()
    elif field == 2:
        if value < 0 or value > 11:
            return "ERR ROOT"
        track.root = value
        track.clear_harmony()
    else:
        if value != 0 and value != 1:
            return "ERR MODE"
        track.mode = value
        track.clear_harmony()
    return None


def delete_track(store, track_id):
    track = store.find(track_id)
    if track is None:
        return "ERR NOT_FOUND"
    store.remove(track)
    return None


def harmonize_track(store, track_id, style):
    track = store.find(track_id)
    if track is None:
        return {"err": "ERR NOT_FOUND"}
    count_notes = len(track.notes)
    if count_notes == 0:
        return {"err": "ERR EMPTY_TRACK"}
    amount = (count_notes * track.level + 99) // 100
    interval = interval_for(track.mode, style)
    harmony = []
    for index in range(amount):
        source = track.notes[index]
        pitch = source.pitch + interval
        while pitch > 127:
            pitch -= 12
        guard = 0
        while not in_scale(pitch, track.root, track.mode) and guard < 6:
            pitch += 1
            if pitch > 127:
                pitch -= 12
            guard += 1
        harmony.append(Event(pitch, source.duration, index))
    track.harmony = harmony
    coverage = (amount * 100) // count_notes
    distinct = len(set(event.pitch for event in harmony))
    run = longest_run(track.notes)
    score = coverage * 6 + track.level * 3 + run * 8 + distinct * 2
    if score > 1000:
        score = 1000
    track.score = score
    return {
        "err": None,
        "count": amount,
        "coverage": coverage,
        "score": score,
        "style": style,
    }


def normalized_set(field, value):
    if field == 2:
        return root_name(value)
    if field == 3:
        return mode_name(value)
    return str(value)
