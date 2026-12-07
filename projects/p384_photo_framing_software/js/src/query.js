"use strict";

const P = require("./parser");
const R = require("./ranking");

function selectFrames(st, styleFilter, minBorder) {
  const picked = [];
  for (let i = 0; i < st.frames.length; i += 1) {
    const frame = st.frames[i];
    if (styleFilter !== "*" && frame.style !== styleFilter) {
      continue;
    }
    if (frame.border < minBorder) {
      continue;
    }
    picked.push(frame);
  }
  return picked;
}

function cmdList(st, tokens) {
  if (!st.hasCanvas) {
    return { lines: ["ERR NO_CANVAS"], ok: false };
  }
  if (!P.arity(tokens, 4)) {
    return { lines: ["ERR ARG"], ok: false };
  }
  const key = tokens[1];
  if (!P.inSet(key, P.SORTS)) {
    return { lines: ["ERR SORT"], ok: false };
  }
  const styleFilter = tokens[2];
  if (styleFilter !== "*" && !P.inSet(styleFilter, P.STYLES)) {
    return { lines: ["ERR STYLE"], ok: false };
  }
  const minBorder = P.parseUnsigned(tokens[3]);
  if (!minBorder.ok) {
    return { lines: ["ERR ARG"], ok: false };
  }
  const picked = selectFrames(st, styleFilter, minBorder.value);
  const ordered = R.sortFrames(picked, key);
  const lines = ["OK LIST " + ordered.length];
  for (let i = 0; i < ordered.length; i += 1) {
    lines.push(ordered[i].render());
  }
  return { lines, ok: true };
}

function findByStyle(st, style) {
  const hits = [];
  for (let i = 0; i < st.frames.length; i += 1) {
    if (st.frames[i].style === style) {
      hits.push(st.frames[i].id);
    }
  }
  return hits;
}

function borderRange(st, low, high) {
  const hits = [];
  for (let i = 0; i < st.frames.length; i += 1) {
    const frame = st.frames[i];
    if (frame.border >= low && frame.border <= high) {
      hits.push(frame);
    }
  }
  return hits;
}

function overlapping(st, x, y, w, h) {
  const hits = [];
  for (let i = 0; i < st.frames.length; i += 1) {
    const frame = st.frames[i];
    if (frame.x + frame.w < x) {
      continue;
    }
    if (frame.x > x + w) {
      continue;
    }
    if (frame.y + frame.h < y) {
      continue;
    }
    if (frame.y > y + h) {
      continue;
    }
    hits.push(frame.id);
  }
  return hits;
}

module.exports = { selectFrames, cmdList, findByStyle, borderRange, overlapping };
