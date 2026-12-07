"use strict";

const parser = require("./parser");
const query = require("./query");

function computeMetrics(track) {
  const chords = track.chords;
  const seen = new Set();
  for (let i = 0; i < chords.length; i += 1) {
    seen.add(chords[i].pc);
  }
  const distinct = seen.size;
  let motion = 0;
  for (let i = 0; i < chords.length - 1; i += 1) {
    const posA = (chords[i].pc * 7) % 12;
    const posB = (chords[i + 1].pc * 7) % 12;
    let step = posB - posA;
    if (step < 0) {
      step = -step;
    }
    if (step > 6) {
      step = 12 - step;
    }
    motion += step;
  }
  let tension = 0;
  for (let i = 0; i < chords.length; i += 1) {
    const chord = chords[i];
    tension += query.chordTension(chord.pc, chord.qual, track.root, track.mode);
  }
  let cadence = 0;
  for (let i = 0; i < chords.length - 1; i += 1) {
    const delta = (chords[i + 1].pc - chords[i].pc + 12) % 12;
    if (delta === 5 && chords[i + 1].pc === track.root) {
      cadence += 1;
    }
  }
  const complexity = chords.length * 3 + distinct * 2 + motion + tension * 2 + cadence * 5;
  return [distinct, motion, tension, cadence, complexity];
}

function analyzeTrack(track) {
  const metrics = computeMetrics(track);
  const lines = [
    "TRACK " + track.tid + " " + parser.noteName(track.root) + " " + track.mode + " " + track.tempo + " " + track.length(),
    "METRICS " + metrics[0] + " " + metrics[1] + " " + metrics[2] + " " + metrics[3] + " " + metrics[4],
  ];
  const rows = query.chordRows(track);
  for (let i = 0; i < rows.length; i += 1) {
    lines.push(rows[i]);
  }
  const pattern = query.intervalPattern(track.chords);
  lines.push("PATTERN " + pattern[0] + " " + pattern[1] + "-" + pattern[2]);
  lines.push("END");
  return lines;
}

function analyzeAll(store) {
  const tracks = store.allTracks();
  const qualCounts = [0, 0, 0, 0, 0, 0, 0];
  const rootCounts = [0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0];
  const rootSet = new Set();
  const scores = [];
  let totalChords = 0;
  let totalTension = 0;
  let totalComplexity = 0;
  for (let t = 0; t < tracks.length; t += 1) {
    const track = tracks[t];
    for (let i = 0; i < track.chords.length; i += 1) {
      const chord = track.chords[i];
      qualCounts[chord.qual] += 1;
      rootCounts[chord.pc] += 1;
      rootSet.add(chord.pc);
      totalChords += 1;
      totalTension += query.chordTension(chord.pc, chord.qual, track.root, track.mode);
    }
    const metrics = computeMetrics(track);
    totalComplexity += metrics[4];
    scores.push(metrics[4]);
  }
  let mean = 0;
  let median = 0;
  if (tracks.length > 0) {
    mean = Math.floor(totalComplexity / tracks.length);
    scores.sort(function (left, right) { return left - right; });
    median = scores[Math.floor((scores.length - 1) / 2)];
  }
  const lines = [
    "STATS " + tracks.length + " " + totalChords + " " + mean + " " + median + " " + rootSet.size + " " + totalTension,
    "QUAL " + qualCounts.join(" "),
    "ROOT " + rootCounts.join(" "),
    "END",
  ];
  return lines;
}

module.exports = {
  computeMetrics: computeMetrics,
  analyzeTrack: analyzeTrack,
  analyzeAll: analyzeAll,
};
