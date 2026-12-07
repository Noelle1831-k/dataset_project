"use strict";

const { KINDS, EFFECTS, TRACKS, MAX_CLIPS, MAX_TIME } = require("./domain");
const { LexError, parseKv, intField } = require("./lexer");

function primary(left, right, key) {
  let a;
  let b;
  if (key === "start") {
    a = left.start;
    b = right.start;
  } else if (key === "dur") {
    a = left.duration;
    b = right.duration;
  } else if (key === "id") {
    a = left.ident;
    b = right.ident;
  } else if (key === "effect") {
    a = left.effect;
    b = right.effect;
  } else {
    a = left.asset;
    b = right.asset;
  }
  return a < b ? -1 : (a > b ? 1 : 0);
}

function compareClips(left, right, key, descending) {
  const outcome = primary(left, right, key);
  if (outcome !== 0) {
    return descending ? -outcome : outcome;
  }
  if (left.start !== right.start) {
    return left.start < right.start ? -1 : 1;
  }
  if (left.ident === right.ident) {
    return 0;
  }
  return left.ident < right.ident ? -1 : 1;
}

function matches(registry, clip, kind, effect, low, high, track) {
  const asset = registry.assets[clip.asset];
  if (asset === undefined) {
    return false;
  }
  if (kind !== undefined && asset.kind !== kind) {
    return false;
  }
  if (effect !== undefined && clip.effect !== effect) {
    return false;
  }
  if (track !== undefined && clip.track !== track) {
    return false;
  }
  if (low !== undefined && clip.duration < low) {
    return false;
  }
  if (high !== undefined && clip.duration > high) {
    return false;
  }
  return true;
}

function selectClips(registry, values) {
  if (values.kind !== undefined && !KINDS.includes(values.kind)) {
    throw new LexError("SYNTAX");
  }
  if (values.effect !== undefined && !EFFECTS.includes(values.effect)) {
    throw new LexError("SYNTAX");
  }
  if (values.track !== undefined && !TRACKS.includes(values.track)) {
    throw new LexError("SYNTAX");
  }
  const sortKey = values.sort !== undefined ? values.sort : "start";
  if (!["start", "dur", "id", "effect", "asset"].includes(sortKey)) {
    throw new LexError("SYNTAX");
  }
  const order = values.order !== undefined ? values.order : "asc";
  if (order !== "asc" && order !== "desc") {
    throw new LexError("SYNTAX");
  }
  const low = values.min !== undefined
    ? intField(values, "min", undefined, 0, MAX_TIME) : undefined;
  const high = values.max !== undefined
    ? intField(values, "max", undefined, 0, MAX_TIME) : undefined;
  if (low !== undefined && high !== undefined && low > high) {
    throw new LexError("RANGE");
  }
  const limit = intField(values, "limit", MAX_CLIPS, 0, MAX_CLIPS);
  const selected = registry.order
    .filter((ident) => registry.clips[ident] !== undefined)
    .map((ident) => registry.clips[ident])
    .filter((clip) => matches(registry, clip, values.kind, values.effect,
      low, high, values.track));
  selected.sort((a, b) => compareClips(a, b, sortKey, order === "desc"));
  return selected.slice(0, limit);
}

function renderClip(registry, clip) {
  const asset = registry.assets[clip.asset];
  return `CLIP id=${clip.ident} asset=${clip.asset} kind=${asset.kind} ` +
    `track=${clip.track} start=${clip.start} dur=${clip.duration} ` +
    `effect=${clip.effect} strength=${clip.strength} gain=${clip.gain}`;
}

function runFilter(registry, tokens) {
  const values = parseKv(tokens,
    ["kind", "effect", "min", "max", "track", "sort", "order", "limit"], []);
  const selected = selectClips(registry, values);
  const lines = [`OK FILTER count=${selected.length}`];
  for (const clip of selected) {
    lines.push(renderClip(registry, clip));
  }
  return lines;
}

module.exports = { compareClips, selectClips, renderClip, runFilter };
