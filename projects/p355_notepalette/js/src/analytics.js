"use strict";

function tdiv(a, b) {
  if (b <= 0) {
    return 0;
  }
  return Math.trunc(a / b);
}

function lumOf(col) {
  const total = col.r * 299 + col.g * 587 + col.b * 114;
  return Math.floor(total / 1000);
}

function hueOf(col) {
  const r = col.r;
  const g = col.g;
  const b = col.b;
  let mx = r;
  if (g > mx) {
    mx = g;
  }
  if (b > mx) {
    mx = b;
  }
  let mn = r;
  if (g < mn) {
    mn = g;
  }
  if (b < mn) {
    mn = b;
  }
  const delta = mx - mn;
  if (delta === 0) {
    return -1;
  }
  let hue = 0;
  if (mx === r) {
    hue = tdiv(60 * (g - b), delta);
  } else if (mx === g) {
    hue = 120 + tdiv(60 * (b - r), delta);
  } else {
    hue = 240 + tdiv(60 * (r - g), delta);
  }
  if (hue < 0) {
    hue += 360;
  }
  if (hue >= 360) {
    hue -= 360;
  }
  return hue;
}

function bucketOf(col) {
  const hue = hueOf(col);
  if (hue < 0) {
    return -1;
  }
  return Math.floor(hue / 30);
}

function popcount(mask) {
  let bits = 0;
  let rest = mask;
  while (rest !== 0) {
    bits += rest & 1;
    rest = rest >> 1;
  }
  return bits;
}

function hueMask(colors) {
  let mask = 0;
  for (let i = 0; i < colors.length; i += 1) {
    const bucket = bucketOf(colors[i]);
    if (bucket >= 0) {
      mask = mask | (1 << bucket);
    }
  }
  return mask;
}

function paletteStats(colors) {
  let count = colors.length;
  let total = 0;
  let lo = 255;
  let hi = 0;
  for (let i = 0; i < colors.length; i += 1) {
    const value = lumOf(colors[i]);
    total += value;
    if (value < lo) {
      lo = value;
    }
    if (value > hi) {
      hi = value;
    }
  }
  if (count === 0) {
    return { n: 0, avg: 0, min: 0, max: 0, buckets: 0, contrast: 100 };
  }
  const avg = Math.floor(total / count);
  const mask = hueMask(colors);
  const contrast = Math.floor(((hi + 13) * 100) / (lo + 13));
  return { n: count, avg: avg, min: lo, max: hi, buckets: popcount(mask), contrast: contrast };
}

function scoreOf(stats) {
  const spread = stats.max - stats.min;
  return stats.buckets * 1000 + stats.avg * 2 + spread;
}

function aggregate(store) {
  const palettes = store.count();
  let total = 0;
  let colors = 0;
  let mask = 0;
  const ids = store.ids();
  for (let i = 0; i < ids.length; i += 1) {
    const entries = store.palettes[ids[i]].colors;
    colors += entries.length;
    mask = mask | hueMask(entries);
    for (let j = 0; j < entries.length; j += 1) {
      total += lumOf(entries[j]);
    }
  }
  if (colors === 0) {
    return { palettes: palettes, colors: 0, avg: 0, buckets: 0 };
  }
  return {
    palettes: palettes, colors: colors,
    avg: Math.floor(total / colors), buckets: popcount(mask)
  };
}

module.exports = { tdiv, lumOf, hueOf, bucketOf, popcount, hueMask, paletteStats, scoreOf, aggregate };
