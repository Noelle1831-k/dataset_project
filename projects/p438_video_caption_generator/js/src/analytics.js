"use strict";
/* Aggregate report metrics: totals, floored means, integer medians. */

const ranking = require("./ranking");

function summarise(store) {
  const videos = store.all_videos();
  const lengths = [];
  let words = 0;
  let over_budget = 0;
  let total_dur = 0;
  for (const video of videos) {
    total_dur += video.dur;
    for (const seg of video.segs) {
      const span = seg.end - seg.start;
      lengths.push(span);
      const text = seg.text;
      words += text.split(" ").length;
      if (text.length > ranking.char_budget(span)) {
        over_budget += 1;
      }
    }
  }
  let generated = 0;
  let score_sum = 0;
  for (const video of videos) {
    if (video.generated) {
      generated += 1;
      score_sum += video.score;
    }
  }
  let mean_score = 0;
  if (generated > 0) {
    mean_score = Math.floor(score_sum / generated);
  }
  let median_seg = 0;
  if (lengths.length) {
    lengths.sort((a, b) => a - b);
    const n = lengths.length;
    const mid = Math.floor(n / 2);
    if (n % 2 === 1) {
      median_seg = lengths[mid];
    } else {
      median_seg = Math.floor((lengths[mid - 1] + lengths[mid]) / 2);
    }
  }
  return {
    videos: videos.length, generated, segs: lengths.length, dur: total_dur,
    mean: mean_score, median: median_seg, over: over_budget, words,
  };
}

function format_stats(metrics) {
  return "OK STATS " + metrics.videos + " " + metrics.generated + " " +
    metrics.segs + " " + metrics.dur + " " + metrics.mean + " " +
    metrics.median + " " + metrics.over + " " + metrics.words;
}

function handle_stats(store, args) {
  if (args.length) {
    return ["ERR ARG"];
  }
  return [format_stats(summarise(store))];
}

module.exports = { summarise, format_stats, handle_stats };
