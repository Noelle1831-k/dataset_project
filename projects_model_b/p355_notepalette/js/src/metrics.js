"use strict";

function paletteStats(palette) {
  const count = palette.colors.length;
  if (count === 0) {
    return { count: 0, mean_sat: 0, mean_val: 0, contrast: 0, balance: 0 };
  }
  let satTotal = 0;
  let valTotal = 0;
  let minLum = 255;
  let maxLum = 0;
  for (const color of palette.colors) {
    satTotal += color.sat;
    valTotal += color.val;
    minLum = Math.min(minLum, color.lum);
    maxLum = Math.max(maxLum, color.lum);
  }
  const meanSat = Math.floor(satTotal / count);
  const meanVal = Math.floor(valTotal / count);
  const contrast = Math.floor(((maxLum - minLum) * 10000) / 255);
  const balance = Math.max(0, 10000 - Math.abs(meanSat - 5000) - Math.abs(meanVal - 5000));
  return { count, mean_sat: meanSat, mean_val: meanVal, contrast, balance };
}

function renderDetail(palette, stats, colors) {
  const lines = ["REPORT pid=" + palette.pid + " name=" + palette.name +
    " category=" + palette.category + " layout=" + palette.layout +
    " colors=" + stats.count + " mean_sat=" + stats.mean_sat +
    " mean_val=" + stats.mean_val + " contrast=" + stats.contrast +
    " balance=" + stats.balance];
  colors.forEach((color, at) => {
    lines.push("C " + (at + 1) + " " + color.hex + " role=" + color.role +
      " hue=" + color.hue + " sat=" + color.sat + " val=" + color.val +
      " lum=" + color.lum + " note=" + color.note);
  });
  return lines;
}

function renderFilter(category, sortKey, matched, rows) {
  const lines = ["FILTER category=" + category + " sort=" + sortKey +
    " matched=" + matched + " shown=" + rows.length];
  for (const row of rows) {
    lines.push("P " + row.palette.pid + " name=" + row.palette.name +
      " colors=" + row.stats.count + " balance=" + row.stats.balance +
      " contrast=" + row.stats.contrast);
  }
  return lines;
}

function renderRank(metric, total, rows) {
  const lines = ["RANK metric=" + metric + " total=" + total + " shown=" + rows.length];
  rows.forEach((row, at) => {
    lines.push("R " + (at + 1) + " " + row.palette.pid + " name=" + row.palette.name +
      " " + metric + "=" + row.value + " colors=" + row.palette.colors.length);
  });
  return lines;
}

module.exports = { paletteStats, renderDetail, renderFilter, renderRank };
