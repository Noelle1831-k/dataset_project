"""Stateful caption operations, policy checks, and rollback application."""

from domain import (
    COLORS, MAX_CONF, MAX_DURATION_MS, MAX_SIZE,
    MIN_CONF, MIN_SIZE, ORDERS, SORTS, make_cue,
)
from journal import JournalLog
from lexer import InputError, decode_choice, decode_id, decode_int, decode_lang, decode_text
from metrics import aggregate, cue_line, rank_line, summary_line, track_line
from registry import Registry
from search import FilterSpec, rank_tracks, select_cues


def _shape(pairs, required, optional):
    """Reject unknown keys and omitted mandatory keys with ARG."""
    allowed = required | optional
    for key in pairs:
        if key not in allowed:
            raise InputError("ARG")
    for key in required:
        if key not in pairs:
            raise InputError("ARG")


def _bounded(pairs, key, low, high):
    return decode_int(pairs[key], low, high)


class OperationEngine:
    """Coordinates repository mutations, journal entries, and read-only views."""

    def __init__(self):
        self.registry = Registry()
        self.journal = JournalLog()

    def register(self, pairs):
        """Create a caption track and journal its registration."""
        _shape(pairs, {"id", "lang", "duration_ms"}, set())
        track_id = decode_id(pairs["id"])
        lang = decode_lang(pairs["lang"])
        duration = _bounded(pairs, "duration_ms", 1, MAX_DURATION_MS)
        track = self.registry.add_track(track_id, lang, duration)
        self.journal.record("REGISTER", track_id)
        return [
            f"OK REGISTER track={track.track_id} lang={track.lang} "
            f"duration_ms={track.duration_ms} order={track.order}"
        ]

    def caption(self, pairs):
        """Append one cue after span, style, and confidence policy checks."""
        _shape(
            pairs,
            {"track", "start", "end", "text", "size", "color", "confidence"},
            set(),
        )
        track_id = decode_id(pairs["track"])
        start = _bounded(pairs, "start", 0, MAX_DURATION_MS - 1)
        end = _bounded(pairs, "end", 1, MAX_DURATION_MS)
        text = decode_text(pairs["text"])
        size = _bounded(pairs, "size", MIN_SIZE, MAX_SIZE)
        color = decode_choice(pairs["color"], COLORS)
        confidence = _bounded(pairs, "confidence", MIN_CONF, MAX_CONF)
        track = self.registry.find(track_id)
        if end <= start or end > track.duration_ms:
            raise InputError("ARG")
        cue = make_cue(start, end, text, size, color, confidence)
        self.registry.add_cue(track_id, cue)
        self.journal.record("CAPTION", track_id, cue.clone())
        return [
            f"OK CAPTION track={track_id} start={start} end={end} "
            f"conf={confidence} cues={track.cue_count()}"
        ]

    def update(self, pairs):
        """Mutate at least one field of a cue, preserving an inverse snapshot."""
        optional = {"end", "text", "size", "color", "confidence"}
        _shape(pairs, {"track", "start"}, optional)
        if not any(key in pairs for key in optional):
            raise InputError("ARG")
        track_id = decode_id(pairs["track"])
        start = _bounded(pairs, "start", 0, MAX_DURATION_MS - 1)
        track = self.registry.find(track_id)
        cue = track.cues.get(start)
        if cue is None:
            raise InputError("NOTFOUND")
        previous = cue.clone()
        end = cue.end_ms
        text = cue.text
        size = cue.size
        color = cue.color
        confidence = cue.confidence
        if "end" in pairs:
            end = _bounded(pairs, "end", 1, MAX_DURATION_MS)
            if end <= start or end > track.duration_ms:
                raise InputError("ARG")
        if "text" in pairs:
            text = decode_text(pairs["text"])
        if "size" in pairs:
            size = _bounded(pairs, "size", MIN_SIZE, MAX_SIZE)
        if "color" in pairs:
            color = decode_choice(pairs["color"], COLORS)
        if "confidence" in pairs:
            confidence = _bounded(pairs, "confidence", MIN_CONF, MAX_CONF)
        replacement = make_cue(start, end, text, size, color, confidence)
        self.registry.put_cue(track, replacement)
        self.journal.record("UPDATE", track_id, previous=previous)
        return [
            f"OK UPDATE track={track_id} start={start} end={end} "
            f"conf={confidence} cues={track.cue_count()}"
        ]

    def remove(self, pairs):
        """Delete a cue and journal the removed value for replay."""
        _shape(pairs, {"track", "start"}, set())
        track_id = decode_id(pairs["track"])
        start = _bounded(pairs, "start", 0, MAX_DURATION_MS - 1)
        track, cue = self.registry.remove_cue(track_id, start)
        self.journal.record("REMOVE", track_id, cue.clone())
        return [f"OK REMOVE track={track_id} start={start} cues={track.cue_count()}"]

    def rollback(self, pairs):
        """Revert the newest successful mutations in strict LIFO order."""
        _shape(pairs, {"steps"}, set())
        steps = _bounded(pairs, "steps", 1, 1000000000)
        entries = self.journal.rewind(steps)
        for entry in entries:
            if entry.kind == "REGISTER":
                self.registry.remove_track(entry.track_id)
            elif entry.kind == "CAPTION":
                self.registry.remove_cue(entry.track_id, entry.cue.start_ms)
            elif entry.kind == "UPDATE":
                self.registry.restore_cue(entry.track_id, entry.previous)
            elif entry.kind == "REMOVE":
                self.registry.restore_cue(entry.track_id, entry.cue)
        return [
            f"OK ROLLBACK steps={steps} journal={self.journal.size()} "
            f"tracks={len(self.registry.tracks)} cues={self.registry.total_cues}"
        ]

    def filter(self, pairs):
        """Scan cues through predicate, ordering, and top-K controls."""
        optional = {
            "track", "lang", "color", "min_conf", "max_conf",
            "min_duration", "sort", "order", "limit",
        }
        _shape(pairs, set(), optional)
        spec = FilterSpec()
        if "track" in pairs:
            spec.track_id = decode_id(pairs["track"])
            self.registry.find(spec.track_id)
        if "lang" in pairs:
            spec.lang = decode_lang(pairs["lang"])
        if "color" in pairs:
            spec.color = decode_choice(pairs["color"], COLORS)
        if "min_conf" in pairs:
            spec.min_conf = _bounded(pairs, "min_conf", MIN_CONF, MAX_CONF)
        if "max_conf" in pairs:
            spec.max_conf = _bounded(pairs, "max_conf", MIN_CONF, MAX_CONF)
        if "min_duration" in pairs:
            spec.min_duration = _bounded(pairs, "min_duration", 0, MAX_DURATION_MS)
        if "sort" in pairs:
            spec.sort_key = decode_choice(pairs["sort"], SORTS)
        if "order" in pairs:
            spec.order = decode_choice(pairs["order"], ORDERS)
        if "limit" in pairs:
            spec.limit = _bounded(pairs, "limit", 1, 1000)
        if spec.min_conf > spec.max_conf:
            raise InputError("ARG")
        matched, rows = select_cues(self.registry, spec)
        lines = [f"OK FILTER matched={matched} shown={len(rows)}"]
        for track, cue in rows:
            lines.append(cue_line(track, cue))
        return lines

    def report(self, pairs):
        """Emit a global numeric report or a single-track caption listing."""
        _shape(pairs, set(), {"track", "top"})
        if "track" in pairs and "top" in pairs:
            raise InputError("ARG")
        if "track" in pairs:
            track_id = decode_id(pairs["track"])
            track = self.registry.find(track_id)
            values = [cue.confidence for cue in track.cues.values()]
            agg = aggregate(values)
            lines = [track_line(track, agg)]
            for start in sorted(track.cues):
                lines.append(cue_line(track, track.cues[start]))
            return lines
        top = 5
        if "top" in pairs:
            top = _bounded(pairs, "top", 1, 10)
        all_pairs = self.registry.all_cues()
        values = [cue.confidence for _, cue in all_pairs]
        agg = aggregate(values)
        total_duration = 0
        for _, cue in all_pairs:
            total_duration += cue.duration()
        lines = [summary_line(len(self.registry.tracks), len(all_pairs), total_duration, agg)]
        for position, track in enumerate(rank_tracks(self.registry, top), 1):
            lines.append(rank_line(position, track))
        return lines
