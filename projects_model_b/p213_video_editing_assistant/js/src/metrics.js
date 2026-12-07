"use strict";

function median(values) {
  if (values.length === 0) return 0;
  const ordered = values.slice().sort((left, right) => left - right);
  const middle = Math.floor(ordered.length / 2);
  if (ordered.length % 2 === 1) return ordered[middle];
  return Math.floor((ordered[middle - 1] + ordered[middle]) / 2);
}

function percentile90(values) {
  if (values.length === 0) return 0;
  const ordered = values.slice().sort((left, right) => left - right);
  return ordered[Math.floor((9 * ordered.length) / 10)];
}

function modalAction(clips) {
  const counts = {};
  for (const clip of clips) counts[clip.action] = (counts[clip.action] || 0) + 1;
  const actions = Object.keys(counts);
  if (actions.length === 0) return "NONE";
  actions.sort((left, right) => counts[right] - counts[left]
    || (left < right ? -1 : left > right ? 1 : 0));
  return actions[0];
}

function reportLines(clips) {
  const count = clips.length;
  if (count === 0) {
    return ["COUNT 0",
      "SUMMARY count=0 total_dur=0 mean_score=0 median_score=0 p90_score=0 top_action=NONE"];
  }
  let totalDur = 0;
  let totalScore = 0;
  const scores = [];
  for (const clip of clips) {
    totalDur += clip.dur;
    totalScore += clip.score;
    scores.push(clip.score);
  }
  const mean = Math.floor(totalScore / count);
  return [`COUNT ${count}`,
    `SUMMARY count=${count} total_dur=${totalDur} mean_score=${mean}`
    + ` median_score=${median(scores)} p90_score=${percentile90(scores)}`
    + ` top_action=${modalAction(clips)}`];
}

module.exports = { median, percentile90, modalAction, reportLines };
