"""Command router and stdin -> stdout execution loop."""

import sys

import analytics
import mutations
import query
import ranking
import parser
from history import History
from store import Store

COMMANDS = ["ADD", "SET", "DEL", "UNDO", "SHOW", "LIST", "RANK", "STAT", "HELP"]


class Engine:
    """Owns the store plus undo history and dispatches one line at a time."""

    def __init__(self):
        self.store = Store()
        self.history = History()
        self.quitting = False

    def emit(self, lines):
        for line in lines:
            print(line)

    def run_line(self, raw):
        tokens = parser.tokenize(raw)
        if len(tokens) == 0:
            return
        cmd, rest = parser.parse_command(tokens)
        if cmd == "QUIT":
            self.emit(["OK BYE"])
            self.quitting = True
            return
        handler = self.route(cmd)
        if handler is None:
            self.emit(["ERR UNKNOWN_CMD"])
            return
        handler(rest)

    def route(self, cmd):
        table = {
            "ADD": self.cmd_add,
            "SET": self.cmd_set,
            "DEL": self.cmd_del,
            "UNDO": self.cmd_undo,
            "SHOW": self.cmd_show,
            "LIST": self.cmd_list,
            "RANK": self.cmd_rank,
            "STAT": self.cmd_stat,
            "HELP": self.cmd_help,
        }
        if cmd not in table:
            return None
        return table[cmd]

    def cmd_add(self, rest):
        pair, error = parser.validate_track_args(["ADD"] + rest)
        if error is not None:
            self.emit(["ERR " + error])
            return
        track_id, features = pair
        ok, payload = mutations.add_track(self.store, self.history, track_id, features)
        if not ok:
            self.emit(["ERR " + payload])
            return
        self.emit(["OK ADD " + payload.track_id + " " + payload.mood + " " + str(payload.score)])

    def cmd_set(self, rest):
        pair, error = parser.validate_track_args(["SET"] + rest)
        if error is not None:
            self.emit(["ERR " + error])
            return
        track_id, features = pair
        ok, payload = mutations.set_track(self.store, self.history, track_id, features)
        if not ok:
            self.emit(["ERR " + payload])
            return
        self.emit(["OK SET " + payload.track_id + " " + payload.mood + " " + str(payload.score)])

    def cmd_del(self, rest):
        if len(rest) != 1:
            self.emit(["ERR ARG_COUNT"])
            return
        if not parser.valid_id(rest[0]):
            self.emit(["ERR BAD_ID"])
            return
        ok, payload = mutations.delete_track(self.store, self.history, rest[0])
        if not ok:
            self.emit(["ERR NO_ID"])
            return
        self.emit(["OK DEL " + payload])

    def cmd_undo(self, rest):
        if len(rest) != 0:
            self.emit(["ERR ARG_COUNT"])
            return
        entry = self.history.pop()
        if entry is None:
            self.emit(["ERR EMPTY_HISTORY"])
            return
        mutations.apply_snapshot(self.store, entry.track_id, entry.snapshot)
        self.emit(["OK UNDO " + entry.op + " " + entry.track_id])

    def cmd_show(self, rest):
        if len(rest) != 1:
            self.emit(["ERR ARG_COUNT"])
            return
        if not parser.valid_id(rest[0]):
            self.emit(["ERR BAD_ID"])
            return
        track = self.store.get(rest[0])
        if track is None:
            self.emit(["ERR NO_ID"])
            return
        self.emit([query.format_show(track)])

    def cmd_list(self, rest):
        if len(rest) > 1:
            self.emit(["ERR ARG_COUNT"])
            return
        mood = None
        if len(rest) == 1:
            mood = query.resolve_mood(rest[0])
            if mood is None:
                self.emit(["ERR BAD_MOOD"])
                return
        self.emit(query.format_list(self.store, mood, None))

    def cmd_rank(self, rest):
        if len(rest) < 1 or len(rest) > 2:
            self.emit(["ERR ARG_COUNT"])
            return
        k = parser.parse_int(rest[0])
        if k is None or k < 1:
            self.emit(["ERR BAD_K"])
            return
        mood = None
        if len(rest) == 2:
            mood = query.resolve_mood(rest[1])
            if mood is None:
                self.emit(["ERR BAD_MOOD"])
                return
        tracks = self.store.all_tracks()
        if mood is not None:
            tracks = query.filter_by_mood(tracks, mood)
        rows, actual = ranking.rank_tracks(tracks, k)
        self.emit(ranking.format_rank(rows, actual))

    def cmd_stat(self, rest):
        if len(rest) != 0:
            self.emit(["ERR ARG_COUNT"])
            return
        stats = analytics.compute_stats(self.store.all_tracks())
        self.emit([analytics.format_stats(stats)])

    def cmd_help(self, rest):
        if len(rest) != 0:
            self.emit(["ERR ARG_COUNT"])
            return
        lines = ["OK HELP " + str(len(COMMANDS))]
        for name in COMMANDS:
            lines.append(name)
        self.emit(lines)


def main(argv):
    engine = Engine()
    text = sys.stdin.read()
    for raw in text.split("\n"):
        line = raw.rstrip("\r")
        engine.run_line(line)
        if engine.quitting:
            break
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv))
