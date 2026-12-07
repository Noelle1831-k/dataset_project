"use strict";

const { parseKv, intField } = require("./lexer");

function activeClips(registry) {
  const result = [];
  for (const ident of registry.order) {
    if (registry.clips[ident] !== undefined) {
      result.push(registry.clips[ident]);
    }
  }
  return result;
}

function occupiedLength(clips) {
  const intervals = clips.map((clip) => [clip.start, clip.start + clip.duration]);
  intervals.sort((a, b) => (a[0] - b[0]) || (a[1] - b[1]));
  let occupied = 0;
  let start;
  let end;
  for (const interval of intervals) {
    if (start === undefined) {
      start = interval[0];
      end = interval[1];
    } else if (interval[0] <= end) {
      if (interval[1] > end) {
        end = interval[1];
      }
    } else {
      occupied += end - start;
      start = interval[0];
      end = interval[1];
    }
  }
  if (start !== undefined) {
    occupied += end - start;
  }
  return occupied;
}

function percentile(values, percent) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice().sort((a, b) => a - b);
  return ordered[Math.floor(((ordered.length - 1) * percent) / 100)];
}

function medianValue(values) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice().sort((a, b) => a - b);
  const middle = Math.floor(ordered.length / 2);
  if (ordered.length % 2 === 1) {
    return ordered[middle];
  }
  return Math.floor((ordered[middle - 1] + ordered[middle]) / 2);
}

function assetRanking(clips) {
  const totals = {};
  for (const clip of clips) {
    if (totals[clip.asset] === undefined) {
      totals[clip.asset] = [0, 0];
    }
    totals[clip.asset][0] += clip.duration;
    totals[clip.asset][1] += 1;
  }
  return Object.keys(totals).map((asset) => ({
    asset, duration: totals[asset][0], uses: totals[asset][1],
  })).sort((a, b) => (b.duration - a.duration) ||
    (a.asset < b.asset ? -1 : (a.asset > b.asset ? 1 : 0)));
}

function runReport(registry, tokens) {
  const values = parseKv(tokens, ["top"], []);
  const top = intField(values, "top", 3, 0, 5);
  const clips = activeClips(registry);
  const total = clips.reduce((sum, clip) => sum + clip.duration, 0);
  const occupied = occupiedLength(clips);
  const count = clips.length;
  const mean = count ? Math.floor(total / count) : 0;
  const median = medianValue(clips.map((clip) => clip.duration));
  const p95 = percentile(clips.map((clip) => clip.duration), 95);
  const effects = clips.filter((clip) => clip.effect !== "none").length;
  const gain = clips.reduce((sum, clip) => sum + clip.gain, 0);
  const density = total ? Math.floor(occupied * 10000 / total) : 0;
  const lines = [`OK REPORT assets=${Object.keys(registry.assets).length} ` +
    `clips=${count} total_ms=${total} occupied_ms=${occupied} ` +
    `overlap_ms=${total - occupied} mean_ms=${mean} median_ms=${median} ` +
    `p95_ms=${p95} effects=${effects} gain_bp=${gain} density_bp=${density}`];
  assetRanking(clips).slice(0, top).forEach((row, index) => {
    lines.push(`TOP rank=${index + 1} asset=${row.asset} ms=${row.duration} clips=${row.uses}`);
  });
  return lines;
}

module.exports = { activeClips, occupiedLength, percentile, medianValue, assetRanking, runReport };
