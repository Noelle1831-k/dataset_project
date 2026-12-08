"use strict";

const PALETTES = {
  wave: ".~-+*",
  bars: ".:|#@",
  heat: "-=+*#",
};

function computeStats(track) {
  const ordered = track.values.slice().sort((left, right) => left - right);
  const count = ordered.length;
  let total = 0;
  let squares = 0;
  for (const value of ordered) {
    total += value;
    squares += value * value;
  }
  const mean = Math.floor((total * 100) / count);
  let median;
  if (count % 2 === 0) {
    median = ordered[count / 2 - 1] + ordered[count / 2];
  } else {
    median = ordered[Math.floor(count / 2)] * 2;
  }
  const variance = Math.floor(((count * squares - total * total) * 100) / (count * count));
  return {
    n: count,
    min: ordered[0],
    max: ordered[count - 1],
    mean,
    median,
    variance,
    peak: ordered[count - 1],
  };
}

function formatReport(track, stats) {
  return `REPORT id=${track.trackId} n=${stats.n} min=${stats.min} max=${stats.max} ` +
    `mean_x100=${stats.mean} median_x2=${stats.median} var_x100=${stats.variance} ` +
    `peak=${stats.peak} style=${track.style}`;
}

function renderSpark(track, mode, width) {
  const stats = computeStats(track);
  const low = stats.min;
  const span = stats.max - low;
  const palette = PALETTES[mode];
  let chars = "";
  for (let column = 0; column < width; column += 1) {
    const index = Math.floor((column * track.bars) / width);
    const value = track.values[index];
    let level = span === 0 ? 2 : Math.floor(((value - low) * 4) / span);
    if (level < 0) level = 0;
    if (level > 4) level = 4;
    chars += palette[level];
  }
  return chars;
}

module.exports = { PALETTES, computeStats, formatReport, renderSpark };
