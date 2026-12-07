"use strict";

const { createCliError, MAX_NOTES } = require("./lexer");
const { buildTrack, formatSignature } = require("./domain");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const metrics = require("./metrics");
const search = require("./search");

function createEngine() {
  const registry = createRegistry();
  const journal = createJournal();

  function register(trackId, notes) {
    if (registry.contains(trackId)) throw createCliError("CONFLICT", "id=" + trackId);
    if (!notes.length || notes.length > MAX_NOTES) throw createCliError("ARG");
    journal.record("REGISTER", null, false, registry.revision(), trackId);
    registry.add(buildTrack(trackId, notes));
    registry.bumpRevision();
    return ["OK REGISTER id=" + trackId + " notes=" + String(notes.length)];
  }

  function update(trackId, notes) {
    const prior = registry.requireTrack(trackId);
    if (!notes.length || notes.length > MAX_NOTES) throw createCliError("ARG");
    journal.record("UPDATE", prior, true, registry.revision(), trackId);
    registry.updateNotes(trackId, notes);
    registry.bumpRevision();
    return ["OK UPDATE id=" + trackId + " notes=" + String(notes.length)];
  }

  function remove(trackId) {
    const prior = registry.requireTrack(trackId);
    journal.record("REMOVE", prior, true, registry.revision(), trackId);
    registry.drop(trackId);
    registry.bumpRevision();
    return ["OK REMOVE id=" + trackId];
  }

  function analyze(trackId) {
    const track = registry.requireTrack(trackId);
    journal.record("ANALYZE", track, true, registry.revision(), trackId);
    const result = metrics.inferKey(track.notes);
    track.analyzed = true;
    track.tonic = result.tonic;
    track.mode = result.mode;
    track.confidence = result.confidence;
    track.signature = result.signature;
    registry.bumpRevision();
    return [
      "OK ANALYZE id=" + trackId +
      " key=" + metrics.keyToken(result.tonic, result.mode) +
      " signature=" + formatSignature(result.signature) +
      " confidence_bp=" + String(result.confidence) +
      " notes=" + String(track.notes.length) +
      " unique=" + String(result.uniqueDegrees) +
      " tonic_hits=" + String(result.tonicHits),
    ];
  }

  function filterTracks(mode, tonic, minConfidence) {
    const rows = search.filterTracks(registry.allTracks(), mode, tonic, minConfidence);
    const summary = metrics.rollup(rows);
    const ids = rows.length ? rows.map((track) => track.trackId).join(",") : "none";
    return [
      "OK FILTER count=" + String(rows.length) + " ids=" + ids +
      " avg_bp=" + String(summary.avg) + " median_bp=" + String(summary.median) +
      " p90_bp=" + String(summary.p90) + " outliers=" + String(summary.outliers),
    ];
  }

  function leaderboard(limit, mode) {
    const rows = search.leaderboard(registry.allTracks(), limit, mode);
    const lines = ["OK LEADERBOARD count=" + String(rows.length)];
    for (let index = 0; index < rows.length; index += 1) {
      const track = rows[index];
      lines.push("ROW rank=" + String(index + 1) + " id=" + track.trackId +
        " key=" + metrics.keyToken(track.tonic, track.mode) +
        " signature=" + formatSignature(track.signature) +
        " confidence_bp=" + String(track.confidence) +
        " notes=" + String(track.notes.length));
    }
    return lines;
  }

  function rollback(steps) {
    const revision = journal.rollback(registry, steps);
    return ["OK ROLLBACK steps=" + String(steps) + " revision=" + String(revision) +
      " active=" + String(registry.count())];
  }

  return { register, update, remove, analyze, filterTracks, leaderboard, rollback };
}

module.exports = { createEngine };
