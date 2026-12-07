"use strict";

const parser = require("./parser");
const query = require("./query");

const SAMPLE_MIN = 2;
const SAMPLE_MAX = 64;

function hexOf(r, g, b) {
  const parts = [r, g, b];
  let out = "";
  for (let i = 0; i < 3; i += 1) {
    const v = parts[i];
    out += (v < 16 ? "0" : "") + v.toString(16).toUpperCase();
  }
  return out;
}

function lerp(a, b, num, den) {
  const delta = (b - a) * num;
  if (delta >= 0) {
    return a + Math.floor(delta / den);
  }
  return a - Math.floor(-delta / den);
}

function sampleLines(g, n) {
  const stops = g.sortedStops();
  const lines = ["SAMPLES " + n];
  for (let i = 0; i < n; i += 1) {
    const pos = Math.floor((i * 100) / (n - 1));
    let r = 0;
    let gg = 0;
    let b = 0;
    if (pos <= stops[0][0]) {
      r = stops[0][1];
      gg = stops[0][2];
      b = stops[0][3];
    } else if (pos >= stops[stops.length - 1][0]) {
      const last = stops[stops.length - 1];
      r = last[1];
      gg = last[2];
      b = last[3];
    } else {
      const idx = query.coverage(stops, pos);
      const left = stops[idx];
      const right = stops[idx + 1];
      const den = right[0] - left[0];
      const num = pos - left[0];
      r = lerp(left[1], right[1], num, den);
      gg = lerp(left[2], right[2], num, den);
      b = lerp(left[3], right[3], num, den);
    }
    lines.push(pos + " " + hexOf(r, gg, b));
  }
  return lines;
}

function handleSample(store, args) {
  if (args.length !== 2) {
    return ["ERR ARG"];
  }
  const gid = args[0];
  const nTok = args[1];
  if (!parser.validId(gid)) {
    return ["ERR ID"];
  }
  const g = store.get(gid);
  if (g === undefined) {
    return ["ERR NOID"];
  }
  const n = parser.asInt(nTok);
  if (!parser.inRange(n, SAMPLE_MIN, SAMPLE_MAX)) {
    return ["ERR RANGE"];
  }
  if (g.count() === 0) {
    return ["ERR EMPTY"];
  }
  return sampleLines(g, n);
}

function statsLines(store) {
  const ids = store.ids();
  const count = ids.length;
  let linear = 0;
  let radial = 0;
  let maxstops = 0;
  let opTotal = 0;
  let lumTotal = 0;
  let dark = 0;
  const spans = [];
  for (let i = 0; i < count; i += 1) {
    const g = store.get(ids[i]);
    if (g.gtype === "linear") {
      linear += 1;
    } else {
      radial += 1;
    }
    const sc = g.count();
    if (sc > maxstops) {
      maxstops = sc;
    }
    opTotal += g.opacity;
    const ml = g.meanLum();
    lumTotal += ml;
    if (ml < query.DARK_LIMIT) {
      dark += 1;
    }
    spans.push(g.span());
  }
  const bright = count - dark;
  const meanop = count > 0 ? Math.floor(opTotal / count) : 0;
  const meanlum = count > 0 ? Math.floor(lumTotal / count) : 0;
  spans.sort((a, b) => a - b);
  const median = spans.length > 0 ? spans[(spans.length - 1) >> 1] : 0;
  const stopsTotal = query.stopCount(store, "all");
  return ["STATS count=" + count + " linear=" + linear + " radial=" + radial
    + " stops=" + stopsTotal + " meanop=" + meanop + " medianspan=" + median
    + " maxstops=" + maxstops + " meanlum=" + meanlum + " dark=" + dark
    + " bright=" + bright];
}

module.exports = {
  SAMPLE_MIN, SAMPLE_MAX, hexOf, lerp, sampleLines, handleSample, statsLines,
};
