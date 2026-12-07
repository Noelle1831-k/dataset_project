"use strict";

const { complement, hue, luminance } = require("./domain");

function photoStats(photo) {
  if (photo.colors.size === 0) {
    return { unique: 0, total: 0, mean: 0, median: 0, low: 0, high: 0, dominant: "none" };
  }
  const values = Array.from(photo.colors.keys()).map(luminance).sort((a, b) => a - b);
  const count = values.length;
  const sum = values.reduce((total, value) => total + value, 0);
  const mean = Math.floor(sum / count);
  const median = count % 2
    ? values[Math.floor(count / 2)]
    : Math.floor((values[count / 2 - 1] + values[count / 2]) / 2);
  const ordered = Array.from(photo.colors.entries()).sort(
    (left, right) => (right[1] - left[1]) || (left[0] < right[0] ? -1 : 1),
  );
  return {
    unique: count, total: photo.total, mean, median,
    low: values[0], high: values[count - 1], dominant: "#" + ordered[0][0],
  };
}

function evaluateMetrics() {
  function renderPalette(photo, rows, mode) {
    const lines = [`PALETTE id=${photo.id} mode=${mode} size=${rows.length}`];
    rows.forEach((row, index) => {
      const out = mode === "dominant" ? row.hex : complement(row.hex);
      const role = mode === "dominant" ? "dominant" : "complement";
      lines.push(`PALETTE id=${photo.id} rank=${index + 1} src=#${row.hex} out=#${out} count=${row.count} hue=${hue(row.hex)} lum=${luminance(row.hex)} role=${role}`);
    });
    return lines;
  }

  function renderFilter(photo, matched, rows, order) {
    const lines = [`FILTER id=${photo.id} sort=${order} matched=${matched} shown=${rows.length}`];
    for (const row of rows) {
      lines.push(`COLOR id=${photo.id} hex=#${row.hex} count=${row.count} hue=${row.hue} lum=${row.lum}`);
    }
    return lines;
  }

  function renderInspect(photo) {
    const stats = photoStats(photo);
    return [`INSPECT id=${photo.id} name=${photo.name} unique=${stats.unique} total=${stats.total} mean_lum=${stats.mean} median_lum=${stats.median} min_lum=${stats.low} max_lum=${stats.high} dominant=${stats.dominant}`];
  }

  function renderLeaderboard(rows) {
    const lines = [`LEADERBOARD count=${rows.length}`];
    rows.forEach((row, index) => {
      lines.push(`RANK pos=${index + 1} id=${row.id} name=${row.name} unique=${row.unique} total=${row.total} score=${row.score}`);
    });
    return lines;
  }

  return { photoStats, renderPalette, renderFilter, renderInspect, renderLeaderboard };
}

module.exports = { evaluateMetrics, photoStats };
