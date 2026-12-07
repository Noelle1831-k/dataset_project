"""Stateful mosaic operations, policy rules and threshold alerts."""

import domain
import lexer
import metrics
import search

ALERT_MOTION = 900


class OperationEngine:
    """Applies validated commands to the registry and journals mutations."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def register(self, args):
        """REGISTER <id> <duration_ms> <motion> <tag>."""
        if len(args) != 4:
            return ["ERR ARGS"]
        clip_id = lexer.decode_clip_id(args[0])
        duration = lexer.decode_int(args[1])
        motion = lexer.decode_int(args[2])
        tag = lexer.decode_tag(args[3])
        if clip_id is None or duration is None or motion is None or tag is None:
            return ["ERR SYNTAX"]
        if not lexer.in_range(duration, domain.MIN_DURATION_MS, domain.MAX_DURATION_MS):
            return ["ERR RANGE"]
        if not lexer.in_range(motion, domain.MIN_MOTION, domain.MAX_MOTION):
            return ["ERR RANGE"]
        if self.registry.has_clip(clip_id):
            return ["ERR DUPLICATE"]
        if self.registry.clip_count() >= domain.MAX_CLIPS:
            return ["ERR LIMIT"]
        self.journal.record(self.registry.snapshot())
        self.registry.add_clip(domain.make_clip(clip_id, duration, motion, tag))
        lines = ["OK REGISTER id=%s clips=%d" % (clip_id, self.registry.clip_count())]
        if motion >= ALERT_MOTION:
            lines.append(
                "ALERT HIGH_MOTION id=%s motion=%d band=%s"
                % (clip_id, motion, domain.motion_band(motion))
            )
        return lines

    def remove(self, args):
        """REMOVE <id> — drops the clip and every cell it occupied."""
        if len(args) != 1:
            return ["ERR ARGS"]
        clip_id = lexer.decode_clip_id(args[0])
        if clip_id is None:
            return ["ERR SYNTAX"]
        if not self.registry.has_clip(clip_id):
            return ["ERR NOT_FOUND"]
        self.journal.record(self.registry.snapshot())
        self.registry.drop_clip(clip_id)
        return [
            "OK REMOVE id=%s clips=%d cells=%d"
            % (clip_id, self.registry.clip_count(), self.registry.cell_count())
        ]

    def grid(self, args):
        """GRID <rows> <cols> — evicts cells outside the new capacity."""
        if len(args) != 2:
            return ["ERR ARGS"]
        rows = lexer.decode_int(args[0])
        cols = lexer.decode_int(args[1])
        if rows is None or cols is None:
            return ["ERR SYNTAX"]
        if not domain.fits_grid(rows, cols):
            return ["ERR RANGE"]
        self.journal.record(self.registry.snapshot())
        dropped = self.registry.resize(rows, cols)
        return [
            "OK GRID rows=%d cols=%d cells=%d filled=%d dropped=%d"
            % (rows, cols, self.registry.capacity(), self.registry.cell_count(), dropped)
        ]

    def layer(self, args):
        """LAYER <cell_index> <id> — bind or relocate a clip."""
        if len(args) != 2:
            return ["ERR ARGS"]
        index = lexer.decode_int(args[0])
        clip_id = lexer.decode_clip_id(args[1])
        if index is None or clip_id is None:
            return ["ERR SYNTAX"]
        if index >= self.registry.capacity():
            return ["ERR RANGE"]
        if not self.registry.has_clip(clip_id):
            return ["ERR NOT_FOUND"]
        self.journal.record(self.registry.snapshot())
        previous = self.registry.place(index, clip_id)
        moved = 1 if previous is not None and previous != index else 0
        return [
            "OK LAYER cell=%d id=%s filled=%d moved=%d"
            % (index, clip_id, self.registry.cell_count(), moved)
        ]

    def filter(self, args):
        """FILTER <min_motion> <tag|*>."""
        if len(args) != 2:
            return ["ERR ARGS"]
        floor = lexer.decode_int(args[0])
        if floor is None:
            return ["ERR SYNTAX"]
        if not lexer.in_range(floor, domain.MIN_MOTION, domain.MAX_MOTION):
            return ["ERR RANGE"]
        tag = args[1]
        if tag != domain.TAG_ANY:
            tag = lexer.decode_tag(tag)
            if tag is None:
                return ["ERR SYNTAX"]
        found = search.filter_clips(self.registry.clips, floor, tag)
        if not found:
            return ["EMPTY FILTER min_motion=%d tag=%s matched=0" % (floor, tag)]
        lines = [metrics.format_filter(floor, tag, len(found))]
        for clip in found:
            lines.append(metrics.format_match(clip, self.registry.cell_of(clip.clip_id)))
        return lines

    def render(self, args):
        """RENDER <speed_bp> — derives the playback plan without mutating."""
        if len(args) != 1:
            return ["ERR ARGS"]
        speed = lexer.decode_int(args[0])
        if speed is None:
            return ["ERR SYNTAX"]
        if not lexer.in_range(speed, domain.MIN_SPEED_BP, domain.MAX_SPEED_BP):
            return ["ERR RANGE"]
        if self.registry.cell_count() == 0:
            return ["ERR EMPTY"]
        effects = search.cell_effects(self.registry, speed)
        stats = metrics.summarize(effects, self.registry.capacity())
        lines = [metrics.format_render(stats, speed)]
        for rank, row in enumerate(search.top_rows(effects, 3), 1):
            lines.append(metrics.format_top(rank, row))
        return lines

    def rollback(self, args):
        """ROLLBACK <steps> — replay snapshots from the journal stack."""
        if len(args) != 1:
            return ["ERR ARGS"]
        steps = lexer.decode_int(args[0])
        if steps is None:
            return ["ERR SYNTAX"]
        if steps < 1:
            return ["ERR RANGE"]
        snapshot = self.journal.rollback(steps)
        if snapshot is None:
            return ["ERR EMPTY"]
        self.registry.restore(snapshot)
        return [
            "OK ROLLBACK steps=%d depth=%d clips=%d cells=%d"
            % (
                steps,
                self.journal.depth(),
                self.registry.clip_count(),
                self.registry.cell_count(),
            )
        ]
