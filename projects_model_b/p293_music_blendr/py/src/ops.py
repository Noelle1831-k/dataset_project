"""Stateful command operations, policies, and recovery semantics."""

from domain import (BPM_MAX, BPM_MIN, GAIN_MAX, GAIN_MIN, blend_track,
                    make_track, Track)
from journal import JournalLog
from lexer import int_arg, valid_id
from metrics import (format_blend, format_load, format_rank, format_track,
                     format_update, metric_value, summary_line)
from registry import Repository
from search import rank_tracks


def fail(code):
    return ["ERR " + code]


class OperationEngine:
    """Coordinates the repository, history journal, and query services."""

    def __init__(self):
        self.registry = Repository()
        self.journal = JournalLog()

    def load(self, args):
        if not valid_id(args.get("id")):
            return fail("ARG")
        bpm = int_arg(args, "bpm", BPM_MIN, BPM_MAX)
        gain = int_arg(args, "gain", GAIN_MIN, GAIN_MAX)
        beats = int_arg(args, "beats", 1, 512)
        if bpm is None or gain is None or beats is None:
            return fail("ARG")
        if self.registry.contains(args["id"]):
            return fail("EXISTS")
        track = make_track(args["id"], bpm, gain, beats)
        self.journal.checkpoint(self.registry)
        self.registry.put(track)
        return [format_load(track)]

    def update(self, args):
        if not valid_id(args.get("id")):
            return fail("ARG")
        bpm = int_arg(args, "bpm", BPM_MIN, BPM_MAX)
        gain = int_arg(args, "gain", GAIN_MIN, GAIN_MAX)
        if bpm is None or gain is None:
            return fail("ARG")
        old = self.registry.get(args["id"])
        if old is None:
            return fail("NOT_FOUND")
        track = Track(old.track_id, bpm, gain, old.beats)
        self.journal.checkpoint(self.registry)
        self.registry.put(track)
        return [format_update(track)]

    def remove(self, args):
        track_id = args.get("id")
        if not valid_id(track_id):
            return fail("ARG")
        if not self.registry.contains(track_id):
            return fail("NOT_FOUND")
        self.journal.checkpoint(self.registry)
        self.registry.remove(track_id)
        return ["OK REMOVE id=" + track_id]

    def blend(self, args):
        if not valid_id(args.get("out")) or not valid_id(args.get("a")) or not valid_id(args.get("b")):
            return fail("ARG")
        fade = int_arg(args, "fade", 0, 1000)
        shift = int_arg(args, "shift", -12, 12)
        if fade is None or shift is None:
            return fail("ARG")
        left = self.registry.get(args["a"])
        right = self.registry.get(args["b"])
        if left is None or right is None:
            return fail("NOT_FOUND")
        if self.registry.contains(args["out"]):
            return fail("EXISTS")
        track = blend_track(args["out"], left, right, fade, shift)
        self.journal.checkpoint(self.registry)
        self.registry.put(track)
        return [format_blend(track)]

    def rollback(self, args):
        steps = int_arg(args, "steps", 1, 100)
        if steps is None:
            return fail("ARG")
        undone = self.journal.rollback(self.registry, steps)
        if undone == 0:
            return fail("EMPTY")
        return ["OK ROLLBACK undone=%d active=%d" % (undone, self.registry.count())]

    def inspect(self, args):
        track_id = args.get("id")
        if not valid_id(track_id):
            return fail("ARG")
        track = self.registry.get(track_id)
        if track is None:
            return fail("NOT_FOUND")
        return [format_track(track)]

    def leaderboard(self, args):
        metric = args.get("metric")
        limit = int_arg(args, "n", 1, 20)
        if metric not in ("bpm", "gain", "beats", "energy") or limit is None:
            return fail("ARG")
        tracks = self.registry.all_tracks()
        if not tracks:
            return fail("EMPTY")
        lines = [format_rank(rank, track, metric_value(track, metric))
                 for rank, track in rank_tracks(tracks, metric, limit)]
        lines.append(summary_line(tracks))
        return lines
