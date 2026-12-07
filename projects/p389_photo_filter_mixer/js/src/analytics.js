"use strict";

function idiv(num, den) {
  const sign = num < 0 ? -1 : 1;
  return sign * Math.floor(Math.abs(num) / den);
}

function clamp8(v) {
  if (v < 0) {
    return 0;
  }
  if (v > 255) {
    return 255;
  }
  return v;
}

function luma(r, g, b) {
  return Math.floor((299 * r + 587 * g + 114 * b) / 1000);
}

function evalFilter(store, filt, r, g, b) {
  const op = filt.op;
  if (op === "TINT") {
    return [clamp8(r + filt.a), clamp8(g + filt.b), clamp8(b + filt.c)];
  }
  if (op === "SCALE") {
    return [clamp8(idiv(r * filt.a, 10000)), clamp8(idiv(g * filt.b, 10000)),
      clamp8(idiv(b * filt.c, 10000))];
  }
  if (op === "CONTRAST") {
    return [clamp8(128 + idiv((r - 128) * filt.a, 10000)),
      clamp8(128 + idiv((g - 128) * filt.a, 10000)),
      clamp8(128 + idiv((b - 128) * filt.a, 10000))];
  }
  if (op === "INVERT") {
    return [255 - r, 255 - g, 255 - b];
  }
  if (op === "GRAY") {
    const y = luma(r, g, b);
    return [y, y, y];
  }
  if (op === "DUOTONE") {
    const y = luma(r, g, b);
    const v = clamp8(filt.a + idiv((filt.b - filt.a) * y, 255));
    return [v, v, v];
  }
  if (op === "CHAIN") {
    const first = store.findFilter(filt.refs[0]);
    const second = store.findFilter(filt.refs[1]);
    const mid = evalFilter(store, first, r, g, b);
    return evalFilter(store, second, mid[0], mid[1], mid[2]);
  }
  return [r, g, b];
}

function applyBuffer(store, px, filt, bp) {
  const out = [];
  let i = 0;
  while (i + 2 < px.length) {
    const r = px[i];
    const g = px[i + 1];
    const b = px[i + 2];
    const fr = evalFilter(store, filt, r, g, b);
    out.push(idiv(r * (10000 - bp) + fr[0] * bp, 10000));
    out.push(idiv(g * (10000 - bp) + fr[1] * bp, 10000));
    out.push(idiv(b * (10000 - bp) + fr[2] * bp, 10000));
    i += 3;
  }
  return out;
}

function mixBuffer(store, px, left, right, t) {
  const out = [];
  let i = 0;
  while (i + 2 < px.length) {
    const r = px[i];
    const g = px[i + 1];
    const b = px[i + 2];
    const a = evalFilter(store, left, r, g, b);
    const c = evalFilter(store, right, r, g, b);
    out.push(idiv(a[0] * (10000 - t) + c[0] * t, 10000));
    out.push(idiv(a[1] * (10000 - t) + c[1] * t, 10000));
    out.push(idiv(a[2] * (10000 - t) + c[2] * t, 10000));
    i += 3;
  }
  return out;
}

function computeStats(img) {
  let total = 0;
  let clipped = 0;
  const lum = [];
  for (let i = 0; i < img.n; i += 1) {
    const base = i * 3;
    const r = img.px[base];
    const g = img.px[base + 1];
    const b = img.px[base + 2];
    const y = luma(r, g, b);
    lum.push(y);
    total += y;
    if (r === 0 || g === 0 || b === 0 || r === 255 || g === 255 || b === 255) {
      clipped += 1;
    }
  }
  lum.sort((a, b) => a - b);
  return {
    mean: Math.floor(total / img.n),
    median: lum[Math.floor((img.n - 1) / 2)],
    min: lum[0],
    max: lum[lum.length - 1],
    clipped: clipped,
  };
}

function formatStats(img, stats) {
  return "STATS " + img.id + " pixels=" + img.n + " mean=" + stats.mean +
    " median=" + stats.median + " min=" + stats.min + " max=" + stats.max +
    " clipped=" + stats.clipped;
}

module.exports = { idiv, clamp8, luma, evalFilter, applyBuffer, mixBuffer, computeStats, formatStats };
