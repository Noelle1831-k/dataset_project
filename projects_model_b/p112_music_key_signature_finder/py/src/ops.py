"""Stateful command operations and their domain policy rules."""

from lexer import CliError, MAX_NOTES
from domain import build_track, format_signature
from registry import TrackRegistry
from journal import JournalLog
import metrics
import search


class OperationEngine:
    """Apply mutations, queries and undo against one repository."""

    def __init__(self):
        self.registry = TrackRegistry()
        self.journal = JournalLog()

    def register(self, track_id, notes):
        if self.registry.contains(track_id):
            raise CliError("CONFLICT", "id=" + track_id)
        if not notes or len(notes) > MAX_NOTES:
            raise CliError("ARG")
        self.journal.record("REGISTER", None, False, self.registry.revision, track_id)
        self.registry.add(build_track(track_id, notes))
        self.registry.bump_revision()
        return ["OK REGISTER id=" + track_id + " notes=" + str(len(notes))]

    def update(self, track_id, notes):
        prior = self.registry.require(track_id)
        if not notes or len(notes) > MAX_NOTES:
            raise CliError("ARG")
        self.journal.record("UPDATE", prior, True, self.registry.revision)
        self.registry.update_notes(track_id, notes)
        self.registry.bump_revision()
        return ["OK UPDATE id=" + track_id + " notes=" + str(len(notes))]

    def remove(self, track_id):
        prior = self.registry.require(track_id)
        self.journal.record("REMOVE", prior, True, self.registry.revision)
        self.registry.drop(track_id)
        self.registry.bump_revision()
        return ["OK REMOVE id=" + track_id]

    def analyze(self, track_id):
        track = self.registry.require(track_id)
        self.journal.record("ANALYZE", track, True, self.registry.revision)
        result = metrics.infer_key(track.notes)
        track.analyzed = True
        track.tonic = result.tonic
        track.mode = result.mode
        track.confidence = result.confidence
        track.signature = result.signature
        self.registry.bump_revision()
        line = ("OK ANALYZE id=" + track_id +
                " key=" + metrics.key_token(result.tonic, result.mode) +
                " signature=" + format_signature(result.signature) +
                " confidence_bp=" + str(result.confidence) +
                " notes=" + str(len(track.notes)) +
                " unique=" + str(result.unique_degrees) +
                " tonic_hits=" + str(result.tonic_hits))
        return [line]

    def filter_tracks(self, mode, tonic, min_confidence):
        rows = search.filter_tracks(self.registry.all_tracks(), mode, tonic, min_confidence)
        summary = metrics.rollup(rows)
        ids = ",".join(track.track_id for track in rows) if rows else "none"
        line = ("OK FILTER count=" + str(len(rows)) + " ids=" + ids +
                " avg_bp=" + str(summary["avg"]) +
                " median_bp=" + str(summary["median"]) +
                " p90_bp=" + str(summary["p90"]) +
                " outliers=" + str(summary["outliers"]))
        return [line]

    def leaderboard(self, limit, mode):
        rows = search.leaderboard(self.registry.all_tracks(), limit, mode)
        lines = ["OK LEADERBOARD count=" + str(len(rows))]
        for rank, track in enumerate(rows, 1):
            lines.append("ROW rank=" + str(rank) + " id=" + track.track_id +
                         " key=" + metrics.key_token(track.tonic, track.mode) +
                         " signature=" + format_signature(track.signature) +
                         " confidence_bp=" + str(track.confidence) +
                         " notes=" + str(len(track.notes)))
        return lines

    def rollback(self, steps):
        revision = self.journal.rollback(self.registry, steps)
        line = ("OK ROLLBACK steps=" + str(steps) + " revision=" + str(revision) +
                " active=" + str(self.registry.count()))
        return [line]
