"use strict";
// Statistical rollups and canonical report formatting.
const { bounded, coverageBp } = require("./domain");

function meanScore(scores) {
  if (scores.length === 0) return 0;
  let total = 0;
  for (const score of scores) total += score;
  return Math.floor(total / scores.length);
}

function medianScore(scores) {
  if (scores.length === 0) return 0;
  const ordered = scores.slice().sort((left, right) => left - right);
  const middle = Math.floor(ordered.length / 2);
  if (ordered.length % 2 === 1) return ordered[middle];
  return Math.floor((ordered[middle - 1] + ordered[middle]) / 2);
}

function summaryLine(photos) {
  const scores = photos.map((photo) => photo.score);
  const styles = { color: 0, blur: 0, gradient: 0 };
  for (const photo of photos) styles[photo.bg_style] += 1;
  let lowest = 0;
  let highest = 0;
  if (scores.length > 0) {
    lowest = scores[0];
    highest = scores[0];
    for (const score of scores) {
      if (score < lowest) lowest = score;
      if (score > highest) highest = score;
    }
  }
  return `OK SUMMARY count=${photos.length} mean_score=${meanScore(scores)} `
    + `median_score=${medianScore(scores)} min_score=${lowest} `
    + `max_score=${highest} color=${styles.color} blur=${styles.blur} `
    + `gradient=${styles.gradient}`;
}

function reportLine(photo) {
  const total = photo.width * photo.height;
  return `OK REPORT id=${photo.photo_id} width=${photo.width} `
    + `height=${photo.height} subject_px=${photo.subject_px} `
    + `mask_px=${photo.mask_px} score=${photo.score} `
    + `coverage_bp=${coverageBp(photo.mask_px, total)} `
    + `bg_style=${photo.bg_style} radius=${photo.radius} `
    + `tolerance=${photo.tolerance} state=${photo.state} `
    + `versions=${photo.version}`;
}

function clampScore(value) {
  return bounded(value, 0, 10000);
}

module.exports = { meanScore, medianScore, summaryLine, reportLine, clampScore };
