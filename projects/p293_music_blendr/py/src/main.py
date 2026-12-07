"""Music Blendr command router and stdin/stdout execution loop."""

import sys

from analytics import stats_line
from history import History, parse_steps, undo
from mutations import blend_tracks, delete_track, load_track, set_track
from parser import split_tokens
from query import parse_range, render_list, scan
from ranking import parse_k, render_rank, score_of, top_k
from store import Store


class Engine(object):
    def __init__(self):
        self.store = Store()
        self.history = History()

    def do_load(self, args):
        err, track = load_track(self.store, args)
        if err is not None:
            return [err]
        self.history.record_add(track)
        return ["OK LOAD %s %d" % (track.id, score_of(track))]

    def do_set(self, args):
        err, payload = set_track(self.store, args)
        if err is not None:
            return [err]
        track, field, value = payload
        old_value = track.field(field)
        self.history.record_set(track, field, old_value)
        track.set_field(field, value)
        return ["OK SET %s %s %d" % (track.id, field, value)]

    def do_del(self, args):
        err, track = delete_track(self.store, args)
        if err is not None:
            return [err]
        removed = self.store.remove(track.id)
        if removed is not None:
            self.history.record_remove(removed)
        return ["OK DEL %s" % (track.id)]

    def do_blend(self, args):
        err, track = blend_tracks(self.store, args)
        if err is not None:
            return [err]
        if not self.store.put(track):
            return ["ERR LIMIT"]
        self.history.record_add(track)
        return ["OK BLEND %s %d %d %d" % (
            track.id, track.bpm, track.gain, track.dur)]

    def do_list(self, args):
        err, window = parse_range(args)
        if err is not None:
            return [err]
        tracks = scan(self.store, window[0], window[1])
        return render_list(tracks)

    def do_rank(self, args):
        ok, k = parse_k(args)
        if not ok:
            return ["ERR ARG"]
        return render_rank(top_k(self.store, k))

    def do_stats(self, args):
        if len(args) != 0:
            return ["ERR SYNTAX"]
        return [stats_line(self.store)]

    def do_undo(self, args):
        steps = parse_steps(args)
        if steps is None:
            return ["ERR ARG"]
        err, done = undo(self.store, self.history, steps)
        if err is not None:
            return [err]
        return ["OK UNDO %d" % (done,)]

    def dispatch(self, tokens):
        command = tokens[0]
        args = tokens[1:]
        if command == "LOAD":
            return self.do_load(args)
        if command == "SET":
            return self.do_set(args)
        if command == "DEL":
            return self.do_del(args)
        if command == "BLEND":
            return self.do_blend(args)
        if command == "LIST":
            return self.do_list(args)
        if command == "RANK":
            return self.do_rank(args)
        if command == "STATS":
            return self.do_stats(args)
        if command == "UNDO":
            return self.do_undo(args)
        return ["ERR SYNTAX"]

    def run(self):
        for raw in sys.stdin:
            tokens = split_tokens(raw)
            if not tokens:
                continue
            if tokens[0] == "QUIT":
                break
            for line in self.dispatch(tokens):
                print(line)


def main():
    Engine().run()


if __name__ == "__main__":
    main()
