"""Stateful command operations and atomic timeline policy rules."""
from dataclasses import replace
from domain import (EFFECTS, DomainError, build_asset, default_track,
                    check_effect, check_gain, track_for_kind)
from lexer import LexError, int_field, parse_kv, require_id
from journal import JournalLog
from registry import Registry
import search
import metrics


class OperationEngine:
    """Coordinates parsing, domain validation, mutation and journaling."""

    def __init__(self):
        self.registry = Registry()
        self.journal = JournalLog()

    def _gate(self):
        if not self.journal.can_record():
            raise DomainError("FULL")

    def _record(self):
        self.journal.record(self.registry)

    def handle_import(self, tokens):
        values = parse_kv(tokens, ("id", "kind", "dur"), ("id", "kind", "dur"))
        ident = require_id(values["id"])
        if self.registry.asset_count() >= 128 and ident not in self.registry.assets:
            raise DomainError("FULL")
        duration = int_field(values, "dur")
        asset = build_asset(ident, values["kind"], duration)
        self._gate()
        self.registry.add_asset(asset)
        self._record()
        return ["OK IMPORT id=%s assets=%d" % (ident, self.registry.asset_count())]

    def handle_place(self, tokens):
        values = parse_kv(tokens, ("asset", "at", "in", "out", "track"),
                          ("asset", "at", "in", "out"))
        asset_id = require_id(values["asset"])
        asset = self.registry.get_asset(asset_id)
        track = values.get("track", default_track(asset.kind))
        if not track_for_kind(asset.kind, track):
            raise DomainError("STATE")
        start = int_field(values, "at")
        in_ms = int_field(values, "in")
        out_ms = int_field(values, "out")
        self._gate()
        clip = self.registry.add_clip(asset, track, start, in_ms, out_ms,
                                      "none", 0, 0)
        self._record()
        return ["OK PLACE id=%s dur=%d clips=%d" %
                (clip.ident, clip.duration, self.registry.clip_count())]

    def handle_modify(self, tokens):
        values = parse_kv(tokens, ("id", "at", "in", "out", "track",
                                   "effect", "strength", "gain"), ("id",))
        fields = ("at", "in", "out", "track", "effect", "strength", "gain")
        if not any(key in values for key in fields):
            raise LexError("SYNTAX")
        clip = self.registry.get_clip(require_id(values["id"]))
        asset = self.registry.get_asset(clip.asset)
        start = int_field(values, "at", clip.start)
        in_ms = int_field(values, "in", clip.in_ms)
        out_ms = int_field(values, "out", clip.out_ms)
        track = values.get("track", clip.track)
        if not track_for_kind(asset.kind, track):
            raise DomainError("STATE")
        if "effect" in values:
            effect = values["effect"]
            if "strength" in values:
                strength = int_field(values, "strength")
            else:
                strength = 0 if effect == "none" else 50
        else:
            effect = clip.effect
            strength = int_field(values, "strength", clip.strength)
        gain = int_field(values, "gain", clip.gain)
        check_effect(effect, strength)
        check_gain(gain)
        candidate = replace(clip, track=track, start=start, in_ms=in_ms,
                            out_ms=out_ms, effect=effect, strength=strength,
                            gain=gain)
        from domain import check_trim
        check_trim(asset, in_ms, out_ms, start)
        self._gate()
        self.registry.replace_clip(candidate)
        self._record()
        return ["OK MODIFY id=%s start=%d dur=%d track=%s effect=%s strength=%d gain=%d" %
                (candidate.ident, candidate.start, candidate.duration,
                 candidate.track, candidate.effect, candidate.strength,
                 candidate.gain)]

    def handle_remove(self, tokens):
        values = parse_kv(tokens, ("id",), ("id",))
        ident = require_id(values["id"])
        self.registry.get_clip(ident)
        self._gate()
        self.registry.remove_clip(ident)
        self._record()
        return ["OK REMOVE id=%s clips=%d" %
                (ident, self.registry.clip_count())]

    def handle_rollback(self, tokens):
        values = parse_kv(tokens, ("version",), ("version",))
        target = int_field(values, "version")
        restored = self.journal.restore(target)
        self.registry = restored
        return ["OK ROLLBACK version=%d assets=%d clips=%d" %
                (target, self.registry.asset_count(),
                 self.registry.clip_count())]

    def handle_filter(self, tokens):
        return search.run_filter(self.registry, tokens)

    def handle_report(self, tokens):
        return metrics.run_report(self.registry, tokens)
