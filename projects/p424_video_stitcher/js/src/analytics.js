"use strict";

const storeLib = require("./store");
const ranking = require("./ranking");

function collectStats(store) {
  const clips = store.ordered();
  const live = clips.length;
  let total = 0;
  for (let i = 0; i < clips.length; i += 1) {
    total += clips[i].dur;
  }
  const mean = live > 0 ? Math.floor(total / live) : 0;
  const p50 = lowerMedian(clips);
  const overlap = storeLib.totalOverlap(store);
  const top = ranking.bestCostId(store);
  return { live: live, total: total, mean: mean, p50: p50, overlap: overlap, top: top };
}

function lowerMedian(clips) {
  if (clips.length === 0) {
    return 0;
  }
  const rows = [];
  for (let i = 0; i < clips.length; i += 1) {
    rows.push({ dur: clips[i].dur, id: clips[i].id });
  }
  rows.sort((a, b) => {
    if (a.dur !== b.dur) {
      return a.dur < b.dur ? -1 : 1;
    }
    if (a.id < b.id) {
      return -1;
    }
    if (a.id > b.id) {
      return 1;
    }
    return 0;
  });
  const idx = Math.floor((rows.length - 1) / 2);
  return rows[idx].dur;
}

function cmdStats(store) {
  const s = collectStats(store);
  return "OK " + s.live + " " + s.total + " " + s.mean + " " + s.p50 + " " + s.overlap + " " + s.top;
}

function formatReport(store) {
  const s = collectStats(store);
  const lines = [];
  lines.push("live=" + s.live);
  lines.push("total=" + s.total);
  lines.push("mean=" + s.mean);
  lines.push("p50=" + s.p50);
  lines.push("overlap=" + s.overlap);
  lines.push("top=" + s.top);
  return lines;
}

function bucketDurations(clips, buckets) {
  const width = 8;
  const counts = [];
  for (let i = 0; i < buckets; i += 1) {
    counts.push(0);
  }
  for (let i = 0; i < clips.length; i += 1) {
    let idx = Math.floor(clips[i].dur / width);
    if (idx >= buckets) {
      idx = buckets - 1;
    }
    if (idx < 0) {
      continue;
    }
    counts[idx] += 1;
  }
  return counts;
}

module.exports = { collectStats, lowerMedian, cmdStats, formatReport, bucketDurations };
