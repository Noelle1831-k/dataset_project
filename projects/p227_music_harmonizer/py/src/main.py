import sys

from analytics import stats_line
from history import History, commit_or_rollback
from mutations import (
    add_note,
    add_track,
    delete_track,
    harmonize_track,
    normalized_set,
    update_track,
)
from parser import (
    field_name,
    mode_name,
    parse_field,
    parse_int,
    parse_mode,
    parse_root,
    parse_style,
    root_name,
    style_name,
    tokenize,
    valid_id,
)
from query import all_tracks, filter_tracks, show_track
from ranking import ranking_lines
from store import Store


def handle_add(tokens, store, history):
    if len(tokens) != 6:
        return ["ERR ARG_COUNT"]
    track_id = tokens[1]
    if not valid_id(track_id):
        return ["ERR ID"]
    root = parse_root(tokens[2])
    if root is None:
        return ["ERR ROOT"]
    mode = parse_mode(tokens[3])
    if mode is None:
        return ["ERR MODE"]
    tempo = parse_int(tokens[4])
    if tempo is None:
        return ["ERR NUMBER"]
    level = parse_int(tokens[5])
    if level is None:
        return ["ERR NUMBER"]
    history.push(store)
    error = add_track(store, track_id, root, mode, tempo, level)
    if not commit_or_rollback(history, store, error):
        return [error]
    return ["ADDED {}".format(track_id)]


def handle_note(tokens, store, history):
    if len(tokens) != 4:
        return ["ERR ARG_COUNT"]
    track_id = tokens[1]
    if not valid_id(track_id):
        return ["ERR ID"]
    pitch = parse_int(tokens[2])
    if pitch is None:
        return ["ERR NUMBER"]
    duration = parse_int(tokens[3])
    if duration is None:
        return ["ERR NUMBER"]
    if pitch < 0 or pitch > 127:
        return ["ERR PITCH"]
    if duration < 1 or duration > 16:
        return ["ERR DURATION"]
    history.push(store)
    error = add_note(store, track_id, pitch, duration)
    if not commit_or_rollback(history, store, error):
        return [error]
    track = store.find(track_id)
    return ["NOTED {} {}".format(track_id, track.note_count())]


def handle_harmonize(tokens, store, history):
    if len(tokens) != 3:
        return ["ERR ARG_COUNT"]
    track_id = tokens[1]
    if not valid_id(track_id):
        return ["ERR ID"]
    style = parse_style(tokens[2])
    if style is None:
        return ["ERR STYLE"]
    history.push(store)
    result = harmonize_track(store, track_id, style)
    if not commit_or_rollback(history, store, result["err"]):
        return [result["err"]]
    return [
        "HARMONY {} {} {} {} {}".format(
            track_id,
            style_name(style),
            result["count"],
            result["coverage"],
            result["score"],
        )
    ]


def handle_set(tokens, store, history):
    if len(tokens) != 4:
        return ["ERR ARG_COUNT"]
    track_id = tokens[1]
    if not valid_id(track_id):
        return ["ERR ID"]
    field = parse_field(tokens[2])
    if field is None:
        return ["ERR FIELD"]
    if field == 2:
        value = parse_root(tokens[3])
        invalid = "ERR ROOT"
    elif field == 3:
        value = parse_mode(tokens[3])
        invalid = "ERR MODE"
    else:
        value = parse_int(tokens[3])
        invalid = "ERR NUMBER"
    if value is None:
        return [invalid]
    history.push(store)
    error = update_track(store, track_id, field, value)
    if not commit_or_rollback(history, store, error):
        return [error]
    return [
        "SET {} {} {}".format(
            track_id, field_name(field), normalized_set(field, value)
        )
    ]


def handle_delete(tokens, store, history):
    if len(tokens) != 2:
        return ["ERR ARG_COUNT"]
    track_id = tokens[1]
    if not valid_id(track_id):
        return ["ERR ID"]
    history.push(store)
    error = delete_track(store, track_id)
    if not commit_or_rollback(history, store, error):
        return [error]
    return ["DELETED {}".format(track_id)]


def handle_list(tokens, store):
    if len(tokens) == 1 or (len(tokens) == 2 and tokens[1] == "ALL"):
        return all_tracks(store)
    if len(tokens) < 2:
        return ["ERR ARG_COUNT"]
    mode = tokens[1]
    if mode == "STATS":
        if len(tokens) != 2:
            return ["ERR ARG_COUNT"]
        return [stats_line(store)]
    if mode == "TOP":
        if len(tokens) != 3:
            return ["ERR ARG_COUNT"]
        limit = parse_int(tokens[2])
        if limit is None:
            return ["ERR NUMBER"]
        if limit <= 0:
            return ["ERR VALUE"]
        return ranking_lines(store, limit)
    if mode == "FILTER":
        if len(tokens) != 3:
            return ["ERR ARG_COUNT"]
        minimum = parse_int(tokens[2])
        if minimum is None:
            return ["ERR NUMBER"]
        if minimum < 0 or minimum > 100:
            return ["ERR LEVEL"]
        return filter_tracks(store, minimum)
    if mode == "SHOW":
        if len(tokens) != 3:
            return ["ERR ARG_COUNT"]
        track_id = tokens[2]
        if not valid_id(track_id):
            return ["ERR ID"]
        lines = show_track(store, track_id)
        if lines is None:
            return ["ERR NOT_FOUND"]
        return lines
    if len(tokens) > 2:
        return ["ERR ARG_COUNT"]
    return ["ERR SUBCOMMAND"]


def execute(tokens, store, history):
    command = tokens[0]
    if command == "ADD":
        return handle_add(tokens, store, history)
    if command == "NOTE":
        return handle_note(tokens, store, history)
    if command == "HARMONIZE":
        return handle_harmonize(tokens, store, history)
    if command == "SET":
        return handle_set(tokens, store, history)
    if command == "DEL":
        return handle_delete(tokens, store, history)
    if command == "UNDO":
        if len(tokens) != 1:
            return ["ERR ARG_COUNT"]
        depth = history.undo(store)
        if depth is None:
            return ["ERR UNDO_EMPTY"]
        return ["UNDONE {}".format(depth)]
    if command == "LIST":
        return handle_list(tokens, store)
    return ["ERR UNKNOWN"]


def run_stream(stream):
    store = Store()
    history = History()
    for raw in stream:
        tokens = tokenize(raw)
        if not tokens:
            continue
        if tokens[0] == "QUIT":
            break
        for line in execute(tokens, store, history):
            print(line)


def main():
    run_stream(sys.stdin)


if __name__ == "__main__":
    main()
