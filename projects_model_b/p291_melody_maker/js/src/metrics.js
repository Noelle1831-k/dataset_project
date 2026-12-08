"use strict";

const { pitchBounds, trackBeats, trackVelocity } = require("./domain");

function summarize(track) {
  const notes = track.notes.length;
  const beats = trackBeats(track);
  const bounds = pitchBounds(track);
  if (notes === 0) {
    return { notes: 0, beats, avgdur_bp: 0, low: -1, high: -1,
      range: 0, velavg: 0, density_bp: 0 };
  }
  return { notes, beats, avgdur_bp: Math.floor(beats * 10000 / notes),
    low: bounds.low, high: bounds.high, range: bounds.high - bounds.low,
    velavg: Math.floor(trackVelocity(track) / notes),
    density_bp: Math.floor(notes * 10000 / beats) };
}

function report(track) {
  const stats = summarize(track);
  return `OK REPORT id=${track.ident} style=${track.style} instrument=${track.instrument} tempo=${track.tempo} notes=${stats.notes} beats=${stats.beats} avgdur_bp=${stats.avgdur_bp} low=${stats.low} high=${stats.high} range=${stats.range} velavg=${stats.velavg} density_bp=${stats.density_bp}`;
}

function evaluateMetrics(registry) {
  const tracks = registry.ordered();
  const stats = { tracks: tracks.length, notes: registry.noteTotal(),
    beats: registry.beatTotal(), styles: registry.styleCounts() };
  stats.mean_notes_bp = tracks.length === 0
    ? 0 : Math.floor(stats.notes * 10000 / tracks.length);
  return stats;
}

module.exports = { summarize, report, evaluateMetrics };
