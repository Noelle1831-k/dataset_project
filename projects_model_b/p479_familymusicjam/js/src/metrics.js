"use strict";

// Integer statistical rollups and canonical line formatters.

const domain = require("./domain");

function barsValues(tracks) {
  const vals = [];
  let index = 0;
  while (index < tracks.length) {
    vals.push(tracks[index].bars);
    index += 1;
  }
  return vals.sort((a, b) => a - b);
}

function tempoValues(tracks) {
  const vals = [];
  for (let i = 0; i < tracks.length; i += 1) {
    vals.push(tracks[i].tempo);
  }
  return vals.sort((a, b) => a - b);
}

function meanScore(tracks) {
  let total = 0;
  for (let i = 0; i < tracks.length; i += 1) {
    total += domain.trackScore(tracks[i]);
  }
  if (tracks.length === 0) {
    return 0;
  }
  return Math.floor(total / tracks.length);
}

function medianBars(vals) {
  if (vals.length === 0) {
    return 0;
  }
  return vals[Math.floor((vals.length - 1) / 2)];
}

function p90Tempo(vals) {
  if (vals.length === 0) {
    return 0;
  }
  let index = Math.floor((9 * vals.length + 9) / 10) - 1;
  if (index < 0) {
    index = 0;
  }
  if (index >= vals.length) {
    index = vals.length - 1;
  }
  return vals[index];
}

function outlierCount(tracks, mean) {
  let count = 0;
  for (let i = 0; i < tracks.length; i += 1) {
    const score = domain.trackScore(tracks[i]);
    if (score * 2 < mean || score > mean * 2) {
      count += 1;
    }
  }
  return count;
}

function harmonyBps(tracks) {
  if (tracks.length === 0) {
    return 0;
  }
  let inWindow = 0;
  for (let i = 0; i < tracks.length; i += 1) {
    if (domain.inHarmonyWindow(tracks[i])) {
      inWindow += 1;
    }
  }
  return Math.floor((inWindow * 10000) / tracks.length);
}

function evaluateMetrics(tracks) {
  const mean = meanScore(tracks);
  return {
    count: tracks.length,
    mean,
    medianBars: medianBars(barsValues(tracks)),
    p90Tempo: p90Tempo(tempoValues(tracks)),
    outliers: outlierCount(tracks, mean),
    harmony: harmonyBps(tracks),
  };
}

function renderRow(track) {
  return "ROW id=" + track.id + " instrument=" + track.instrument + " tempo=" + track.tempo +
    " bars=" + track.bars + " level=" + track.level + " score=" + domain.trackScore(track);
}

function renderRows(tracks) {
  const lines = [];
  for (let i = 0; i < tracks.length; i += 1) {
    lines.push(renderRow(tracks[i]));
  }
  return lines;
}

function renderTrack(track) {
  return "TRACK id=" + track.id + " member=" + track.member + " instrument=" + track.instrument +
    " tempo=" + track.tempo + " bars=" + track.bars + " level=" + track.level +
    " score=" + domain.trackScore(track);
}

function renderRank(rank, track) {
  return "RANK " + rank + " " + track.id + " score=" + domain.trackScore(track);
}

function renderReport(registry, journal) {
  const tracks = registry.allTracks();
  if (tracks.length === 0) {
    return { lines: [], error: "EMPTY" };
  }
  const stats = evaluateMetrics(tracks);
  const line = "REPORT count=" + stats.count + " mean=" + stats.mean +
    " median_bars=" + stats.medianBars + " p90_tempo=" + stats.p90Tempo +
    " outliers=" + stats.outliers + " harmony=" + stats.harmony +
    " instruments=" + registry.distinctInstruments() + " journal=" + journal.depth() +
    " revisions=" + journal.totalRevisions();
  return { lines: [line], error: null };
}

function renderFilter(rows) {
  const lines = ["FILTER count=" + rows.length];
  const body = renderRows(rows);
  for (let i = 0; i < body.length; i += 1) {
    lines.push(body[i]);
  }
  return lines;
}

function renderLeaderboard(rows) {
  const lines = ["LEADERBOARD count=" + rows.length];
  for (let i = 0; i < rows.length; i += 1) {
    lines.push(renderRank(i + 1, rows[i]));
  }
  return lines;
}

module.exports = { barsValues, tempoValues, meanScore, medianBars, p90Tempo, outlierCount, harmonyBps, evaluateMetrics, renderRow, renderRows, renderTrack, renderRank, renderReport, renderFilter, renderLeaderboard };
