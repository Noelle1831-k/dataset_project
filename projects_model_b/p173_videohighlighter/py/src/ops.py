"""Stateful command operations, policy gates, and mutation orchestration."""

import domain
import metrics
import search
from journal import JournalLog
from lexer import arity_between, decode_required, exact_arity, parse_int, valid_id
from registry import Registry

ERR_SYNTAX = "ERR SYNTAX"
ERR_ARG = "ERR ARG"


class OperationEngine:
    """Apply validated commands to one registry and its undo journal."""

    def __init__(self):
        self.registry = Registry()
        self.journal = JournalLog()

    def dispatch(self, tokens):
        """Route one non-blank command token list to a handler."""
        command = tokens[0]
        if command == "REGISTER":
            return self.register(tokens)
        if command == "ADD":
            return self.add(tokens)
        if command == "UPDATE":
            return self.update(tokens)
        if command == "REMOVE":
            return self.remove(tokens)
        if command == "ROLLBACK":
            return self.rollback(tokens)
        if command == "REPORT":
            return self.report(tokens)
        if command == "LEADERBOARD":
            return self.leaderboard(tokens)
        return [ERR_SYNTAX]

    def register(self, tokens):
        """Register a fresh video with an empty candidate pool."""
        if not exact_arity(tokens, 3):
            return [ERR_SYNTAX]
        video_id = tokens[1]
        if not valid_id(video_id):
            return [ERR_ARG]
        duration, error = parse_int(tokens[2])
        if error is not None:
            return [error]
        if not domain.valid_duration(duration):
            return ["ERR RANGE"]
        if self.registry.get_video(video_id) is not None:
            return ["ERR EXISTS"]
        self.journal.record(self.registry)
        video = domain.make_video(video_id, duration)
        self.registry.add_video(video)
        return metrics.format_registered(video)

    def add(self, tokens):
        """Add one bounded, non-duplicate highlight candidate."""
        if not exact_arity(tokens, 6):
            return [ERR_SYNTAX]
        video_id, sid = tokens[1], tokens[2]
        if not valid_id(video_id) or not valid_id(sid):
            return [ERR_ARG]
        values, error = decode_required(tokens[3:])
        if error is not None:
            return [error]
        start, end, score = values
        video = self.registry.get_video(video_id)
        if video is None:
            return ["ERR NOTFOUND"]
        if not domain.valid_interval(start, end, video.duration):
            return ["ERR RANGE"]
        if not domain.valid_score(score):
            return ["ERR RANGE"]
        if sid in video.segments:
            return ["ERR EXISTS"]
        if video.count() >= domain.MAX_SEGMENTS:
            return ["ERR RANGE"]
        self.journal.record(self.registry)
        segment = domain.make_segment(sid, start, end, score)
        video.segments[sid] = segment
        return metrics.format_added(video, segment)

    def update(self, tokens):
        """Revise engagement score without changing the interval."""
        if not exact_arity(tokens, 4):
            return [ERR_SYNTAX]
        video_id, sid = tokens[1], tokens[2]
        if not valid_id(video_id) or not valid_id(sid):
            return [ERR_ARG]
        score, error = parse_int(tokens[3])
        if error is not None:
            return [error]
        if not domain.valid_score(score):
            return ["ERR RANGE"]
        video = self.registry.get_video(video_id)
        if video is None:
            return ["ERR NOTFOUND"]
        segment = domain.find_segment(video, sid)
        if segment is None:
            return ["ERR NOTFOUND"]
        self.journal.record(self.registry)
        segment.score = score
        return metrics.format_updated(video, segment)

    def remove(self, tokens):
        """Remove a candidate segment and retain the prior state in the journal."""
        if not exact_arity(tokens, 3):
            return [ERR_SYNTAX]
        video_id, sid = tokens[1], tokens[2]
        if not valid_id(video_id) or not valid_id(sid):
            return [ERR_ARG]
        video = self.registry.get_video(video_id)
        if video is None:
            return ["ERR NOTFOUND"]
        if sid not in video.segments:
            return ["ERR NOTFOUND"]
        self.journal.record(self.registry)
        del video.segments[sid]
        return metrics.format_removed(video, sid)

    def rollback(self, tokens):
        """Undo the requested number of successful state mutations."""
        if not exact_arity(tokens, 2):
            return [ERR_SYNTAX]
        steps, error = parse_int(tokens[1])
        if error is not None:
            return [error]
        if steps < 1 or steps > 1000:
            return ["ERR RANGE"]
        restored = self.journal.rollback(steps)
        if restored is None:
            return ["ERR EMPTY"]
        self.registry = restored
        return metrics.format_rollback(steps, self.registry)

    def report(self, tokens):
        """Build a non-overlapping greedy highlight reel under a budget."""
        if not exact_arity(tokens, 3):
            return [ERR_SYNTAX]
        video_id = tokens[1]
        if not valid_id(video_id):
            return [ERR_ARG]
        budget, error = parse_int(tokens[2])
        if error is not None:
            return [error]
        video = self.registry.get_video(video_id)
        if video is None:
            return ["ERR NOTFOUND"]
        if budget < 100 or budget > video.duration:
            return ["ERR RANGE"]
        selected, used = search.select_reel(video, budget)
        if not selected:
            return ["ERR EMPTY"]
        return metrics.format_reel(video, selected, used)

    def leaderboard(self, tokens):
        """Rank filtered videos by aggregate engagement and pool size."""
        if not arity_between(tokens, 2, 4):
            return [ERR_SYNTAX]
        top_k, error = parse_int(tokens[1])
        if error is not None:
            return [error]
        min_total, min_segments = 0, 0
        if len(tokens) >= 3:
            min_total, error = parse_int(tokens[2])
            if error is not None:
                return [error]
        if len(tokens) == 4:
            min_segments, error = parse_int(tokens[3])
            if error is not None:
                return [error]
        if top_k < 1 or top_k > 100:
            return ["ERR RANGE"]
        if min_total < 0 or min_total > 1_000_000_000:
            return ["ERR RANGE"]
        if min_segments < 0 or min_segments > 1000:
            return ["ERR RANGE"]
        rows = search.rank_videos(self.registry, top_k, min_total, min_segments)
        return metrics.format_leaderboard(rows)
