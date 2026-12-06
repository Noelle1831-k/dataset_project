"use strict";

const { pitchName } = require("./parser");
const { collect } = require("./query");

const MAJOR_STEPS = [0, 2, 4, 5, 7, 9, 11];
const MINOR_STEPS = [0, 2, 3, 5, 7, 8, 10];

function candidateScore(notes, tonic, mode) {
  const steps = mode === "major" ? MAJOR_STEPS : MINOR_STEPS;
  const scale = [];
  for (const step of steps) {
    scale.push((tonic + step) % 12);
  }
  let score = 0;
  let inside = 0;
  for (const note of notes) {
    let matched = false;
    for (const degree of scale) {
      if (note === degree) {
        matched = true;
        break;
      }
    }
    if (matched) {
      score += 100;
      inside += 1;
    } else {
      score -= 45;
    }
    if (note === tonic) {
      score += 30;
    }
    if (note === (tonic + 7) % 12) {
      score += 15;
    }
  }
  let confidence = 0;
  if (score > 0) {
    confidence = Math.floor((score * 10000) / (130 * notes.length));
    if (confidence > 10000) {
      confidence = 10000;
    }
  }
  return { score, confidence, inside };
}

function analyze(notes) {
  let best = null;
  for (let tonic = 0; tonic < 12; tonic += 1) {
    for (const mode of ["major", "minor"]) {
      const candidate = candidateScore(notes, tonic, mode);
      if (best === null || candidate.score > best.score) {
        best = {
          tonic,
          mode,
          score: candidate.score,
          confidence: candidate.confidence,
          inside: candidate.inside,
          notes: notes.length,
        };
      }
    }
  }
  return best;
}

function rankCollections(store, limit) {
  const ranked = [];
  for (const session of collect(store)) {
    const result = analyze(session.notes);
    result.id = session.ident;
    ranked.push(result);
  }
  ranked.sort((left, right) => {
    if (left.confidence !== right.confidence) {
      return right.confidence - left.confidence;
    }
    if (left.score !== right.score) {
      return right.score - left.score;
    }
    return left.id - right.id;
  });
  if (limit < ranked.length) {
    return ranked.slice(0, limit);
  }
  return ranked;
}

function formatKey(result) {
  return `${pitchName(result.tonic)} ${result.mode} ${result.confidence} ${result.score} ${result.inside}/${result.notes}`;
}

module.exports = { candidateScore, analyze, rankCollections, formatKey };
