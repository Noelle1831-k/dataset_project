"""stdin-to-stdout command dispatcher for the lyric analyzer."""

import sys

import analytics
import mutations
import query
from history import History
from parser import parse_command, positive_int, valid_id
from store import Store


def dispatch(line, store, history):
    command, args = parse_command(line)
    if not command:
        return []
    if command == "CREATE":
        return [mutations.create(store, history, args)]
    if command == "ADD":
        return [mutations.add(store, history, args)]
    if command == "SET":
        return [mutations.set_line(store, history, args)]
    if command == "DEL":
        return [mutations.delete(store, history, args)]
    if command == "UNDO":
        if args:
            return ["ERR ARGS"]
        return [history.undo(store)]
    if command == "SHOW":
        return query.show(store, args)
    if command == "REPORT":
        return report(store, args)
    return ["ERR CMD"]


def report(store, args):
    if len(args) != 2:
        return ["ERR ARGS"]
    song_id = args[0]
    if not valid_id(song_id):
        return ["ERR ID"]
    song = store.find(song_id)
    if song is None:
        return ["ERR NO_SONG"]
    limit = positive_int(args[1])
    if limit is None or limit > 20:
        return ["ERR RANGE"]
    return analytics.build_report(song, limit)


def main():
    store = Store()
    history = History()
    for raw in sys.stdin:
        line = raw.strip()
        if not line:
            continue
        if line.upper() == "QUIT":
            break
        for output in dispatch(line, store, history):
            print(output)


if __name__ == "__main__":
    main()
