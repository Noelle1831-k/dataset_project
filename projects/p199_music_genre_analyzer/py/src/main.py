"""stdin/stdout command router for the symbolic music analyzer."""

import sys

from analytics import compute_stats, format_stats
from history import History
from mutations import add_track, update_track, delete_track
from parser import command_name, parse_genre, parse_field, parse_id, tokenize
from ranking import classify, ranked
from store import Store


def run_add(store, history, args):
    track = add_track(store, history, args)
    if isinstance(track, str):
        return track
    prediction = classify(track)
    return "OK ADD {} {} {}".format(track.id, prediction["genre"],
                                     prediction["confidence"])


def run_update(store, history, args):
    track = update_track(store, history, args)
    if isinstance(track, str):
        return track
    prediction = classify(track)
    return "OK UPDATE {} {} {}".format(track.id, prediction["genre"],
                                       prediction["confidence"])


def run_predict(store, args):
    if len(args) != 1:
        return ["ERR ARGS"]
    track_id = parse_id(args[0])
    if track_id is None:
        return ["ERR RANGE"]
    track = store.get(track_id)
    if track is None:
        return ["ERR NOT_FOUND"]
    prediction = classify(track)
    return ["PREDICT {} {} {} {} {}".format(
        track.id, prediction["genre"], prediction["confidence"],
        prediction["runner"], prediction["margin"])]


def run_rank(store, args):
    if len(args) != 2:
        return ["ERR ARGS"]
    genre_text = args[0].lower()
    if genre_text == "all":
        genre_text = "ALL"
    elif parse_genre(genre_text) is None:
        return ["ERR GENRE"]
    limit = parse_field(args[1], 1, 100)
    if limit is None:
        return ["ERR RANGE"]
    rows = ranked(store, genre_text, limit)
    lines = ["RANK {} {}".format(len(rows), genre_text)]
    position = 1
    for item in rows:
        track = item["track"]
        prediction = item["prediction"]
        lines.append("R {} {} {} {}".format(position, track.id,
                                            prediction["genre"],
                                            prediction["confidence"]))
        position += 1
    return lines


def handle(store, history, tokens):
    name = command_name(tokens)
    if name is None:
        return ["ERR UNKNOWN"]
    args = tokens[1:]
    if name == "ADD":
        return [run_add(store, history, args)]
    if name == "UPDATE":
        return [run_update(store, history, args)]
    if name == "DEL":
        if len(args) != 1:
            return ["ERR ARGS"]
        result = delete_track(store, history, args)
        if isinstance(result, str):
            return [result]
        return ["OK DEL {}".format(result)]
    if name == "UNDO":
        if args:
            return ["ERR ARGS"]
        result = history.undo(store)
        if result is None:
            return ["ERR EMPTY_HISTORY"]
        return ["OK UNDO {} {}".format(result[0], result[1])]
    if name == "PREDICT":
        return run_predict(store, args)
    if name == "RANK":
        return run_rank(store, args)
    if args:
        return ["ERR ARGS"]
    return [format_stats(compute_stats(store))]


def run():
    store = Store()
    history = History()
    for raw_line in sys.stdin:
        line = raw_line.strip()
        if not line:
            continue
        tokens = tokenize(line)
        if tokens[0].upper() == "QUIT":
            break
        for reply in handle(store, history, tokens):
            print(reply)
    return 0


if __name__ == "__main__":
    sys.exit(run())
