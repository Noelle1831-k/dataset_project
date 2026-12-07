"use strict";

const { isqrt, truncDiv } = require("./parser");

function signOf(value) {
  if (value > 0) {
    return 1;
  }
  if (value < 0) {
    return -1;
  }
  return 0;
}

function emptyMetrics() {
  return {
    count: 0,
    peak: 0,
    energy: 0,
    mean: 0,
    rms: 0,
    zcr: 0,
    crest: 0,
    median: 0,
  };
}

function computeMetrics(track) {
  const samples = track.samples;
  const count = samples.length;
  if (count === 0) {
    return emptyMetrics();
  }
  let peak = 0;
  let energy = 0;
  let total = 0;
  for (const value of samples) {
    const magnitude = value >= 0 ? value : -value;
    if (magnitude > peak) {
      peak = magnitude;
    }
    energy += value * value;
    total += value;
  }
  const mean = truncDiv(total, count);
  const rms = isqrt(Math.floor(energy / count));
  let zcr = 0;
  let prev = 0;
  for (const value of samples) {
    const sign = signOf(value);
    if (sign !== 0 && prev !== 0 && sign !== prev) {
      zcr += 1;
    }
    if (sign !== 0) {
      prev = sign;
    }
  }
  const ordered = samples.slice().sort((a, b) => a - b);
  let median = 0;
  if (count % 2 === 1) {
    median = ordered[Math.floor(count / 2)];
  } else {
    median = truncDiv(
      ordered[Math.floor(count / 2) - 1] + ordered[Math.floor(count / 2)],
      2
    );
  }
  const crest = rms === 0 ? 0 : truncDiv(peak * 1000, rms);
  return {
    count: count,
    peak: peak,
    energy: energy,
    mean: mean,
    rms: rms,
    zcr: zcr,
    crest: crest,
    median: median,
  };
}

function waveChar(value) {
  const magnitude = value >= 0 ? value : -value;
  if (magnitude === 0) {
    return "_";
  }
  let base = "D";
  if (magnitude < 1500) {
    base = "A";
  } else if (magnitude < 4000) {
    base = "B";
  } else if (magnitude < 8000) {
    base = "C";
  }
  return value > 0 ? base : base.toLowerCase();
}

function renderWave(track) {
  const samples = track.samples;
  const count = samples.length;
  if (count === 0) {
    return "-";
  }
  let width = Math.floor((count * 100) / track.zoom);
  if (width < 1) {
    width = 1;
  }
  if (width > 64) {
    width = 64;
  }
  let span = Math.floor((count * 100) / track.zoom);
  if (span < width) {
    span = width;
  }
  let start = track.pan;
  if (start > count - width) {
    start = count - width;
  }
  if (start < 0) {
    start = 0;
  }
  if (start + span > count) {
    span = count - start;
  }
  const flip = track.rot > 90 || track.rot < -90;
  const chars = [];
  for (let col = 0; col < width; col += 1) {
    let low = Math.floor((span * col) / width);
    let high = Math.floor((span * (col + 1)) / width);
    if (high <= low) {
      high = low + 1;
    }
    let total = 0;
    for (let index = low; index < high; index += 1) {
      total += samples[start + index];
    }
    let avg = truncDiv(total, high - low);
    if (flip) {
      avg = -avg;
    }
    chars.push(waveChar(avg));
  }
  return chars.join("");
}

module.exports = {
  computeMetrics,
  waveChar,
  renderWave,
};
