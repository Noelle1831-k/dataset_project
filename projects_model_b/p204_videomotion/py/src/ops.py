"""Stateful domain operations, policy rules and threshold handling."""
from domain import MAX_BPS, MAX_DURATION_MS, MAX_FRAMES, MAX_LEADERBOARD_K, build_clip
from lexer import ParseError, decode_args, parse_id, parse_int
import metrics
import search


class OperationEngine:
    """Applies protocol commands against a registry and its journal."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal
        self.handlers = {
            "ADD": self.add,
            "MARK": self.mark,
            "TRACK": self.track,
            "FILTER": self.filter,
            "LEADERBOARD": self.leaderboard,
            "REPORT": self.report,
            "ROLLBACK": self.rollback,
        }

    def dispatch(self, cmd, tokens):
        """Route one command, raising ParseError for protocol violations."""
        handler = self.handlers.get(cmd)
        if handler is None:
            raise ParseError("UNKNOWN_CMD")
        return handler(tokens)

    def require_clip(self, raw_id):
        """Resolve a clip or raise the NO_CLIP rejection."""
        clip_id = parse_id(raw_id)
        clip = self.registry.get(clip_id)
        if clip is None:
            raise ParseError("NO_CLIP", clip_id)
        return clip

    def window_for(self, clip, args):
        """Decode an optional start/end window, defaulting to the whole clip."""
        start = parse_int(args.get("start", "0"), 0, clip.frames - 1)
        end = parse_int(args.get("end", str(clip.frames - 1)), 0, clip.frames - 1)
        if start > end:
            raise ParseError("RANGE", "%d:%d" % (start, end))
        return start, end

    def add(self, tokens):
        """Register a clip and journal the inverse deletion."""
        args = decode_args(tokens, ("id", "frames", "duration_ms"))
        clip_id = parse_id(args["id"])
        frames = parse_int(args["frames"], 1, MAX_FRAMES)
        duration = parse_int(args["duration_ms"], 0, MAX_DURATION_MS)
        if self.registry.get(clip_id) is not None:
            raise ParseError("DUP_ID", clip_id)
        self.registry.add(build_clip(clip_id, frames, duration))
        self.journal.record_add(clip_id)
        return ["OK ADD %s frames=%d" % (clip_id, frames)]

    def mark(self, tokens):
        """Record or overwrite one frame sample and journal the prior value."""
        args = decode_args(tokens, ("clip", "frame", "bps"))
        clip = self.require_clip(args["clip"])
        frame = parse_int(args["frame"], 0, clip.frames - 1)
        bps = parse_int(args["bps"], 0, MAX_BPS)
        previous = clip.apply_mark(frame, bps)
        self.journal.record_mark(clip.clip_id, frame, previous)
        self.registry.note("marks")
        return ["OK MARK %s frame=%d bps=%d" % (clip.clip_id, frame, bps)]

    def track(self, tokens):
        """Aggregate a closed frame window into motion statistics."""
        args = decode_args(tokens, ("clip", "start", "end"))
        clip = self.require_clip(args["clip"])
        start, end = self.window_for(clip, args)
        stats = search.track_window(clip, start, end)
        return [
            "OK TRACK %s start=%d end=%d count=%d mean=%d peak=%d peak_bps=%d span=%d"
            % (
                clip.clip_id,
                start,
                end,
                stats["count"],
                stats["mean"],
                stats["peak"],
                stats["peak_bps"],
                stats["span"],
            )
        ]

    def filter(self, tokens):
        """List samples at or above a motion threshold."""
        args = decode_args(tokens, ("clip", "min_bps"), ("start", "end"))
        clip = self.require_clip(args["clip"])
        start, end = self.window_for(clip, args)
        threshold = parse_int(args["min_bps"], 0, MAX_BPS)
        rows = search.filter_frames(clip, threshold, start, end)
        return metrics.format_frame_lines(clip.clip_id, rows)

    def leaderboard(self, tokens):
        """Rank the strongest hotspots of a clip."""
        args = decode_args(tokens, ("clip", "k"))
        clip = self.require_clip(args["clip"])
        k = parse_int(args["k"], 1, MAX_LEADERBOARD_K)
        return search.rank_lines(clip, k)

    def report(self, tokens):
        """Full statistical report for one clip."""
        args = decode_args(tokens, ("clip",))
        clip = self.require_clip(args["clip"])
        return metrics.format_report(clip)

    def rollback(self, tokens):
        """Undo the newest mutation recorded in the journal."""
        decode_args(tokens, ())
        if self.journal.empty():
            raise ParseError("EMPTY_JOURNAL")
        self.journal.replay_last(self.registry)
        return ["OK ROLLBACK depth=%d" % self.journal.depth()]
