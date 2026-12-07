"use strict";

const P = require("./parser");

function cmdCreate(st, tokens) {
  if (!P.arity(tokens, 4)) {
    return { line: "ERR ARG", ok: false };
  }
  const width = P.parseInteger(tokens[1]);
  const height = P.parseInteger(tokens[2]);
  if (!width.ok || !height.ok) {
    return { line: "ERR ARG", ok: false };
  }
  if (!P.inRange(width.value, 1, 100000) || !P.inRange(height.value, 1, 100000)) {
    return { line: "ERR ARG", ok: false };
  }
  if (!P.isName(tokens[3], 16)) {
    return { line: "ERR BG", ok: false };
  }
  st.resetCanvas(width.value, height.value, tokens[3]);
  return { line: "OK CANVAS " + width.value + " " + height.value + " " + tokens[3] + " 0", ok: true };
}

function cmdFrame(st, tokens) {
  if (!st.hasCanvas) {
    return { line: "ERR NO_CANVAS", ok: false };
  }
  if (!P.arity(tokens, 8)) {
    return { line: "ERR ARG", ok: false };
  }
  if (!P.inSet(tokens[1], P.STYLES)) {
    return { line: "ERR STYLE", ok: false };
  }
  const x = P.parseInteger(tokens[2]);
  const y = P.parseInteger(tokens[3]);
  const w = P.parseInteger(tokens[4]);
  const h = P.parseInteger(tokens[5]);
  const border = P.parseInteger(tokens[6]);
  if (!x.ok || !y.ok || !w.ok || !h.ok || !border.ok) {
    return { line: "ERR ARG", ok: false };
  }
  if (!P.inSet(tokens[7], P.EFFECTS)) {
    return { line: "ERR EFFECT", ok: false };
  }
  if (!P.inRange(w.value, 1, 100000) || !P.inRange(h.value, 1, 100000)) {
    return { line: "ERR ARG", ok: false };
  }
  if (!P.inRange(border.value, 0, 1000)) {
    return { line: "ERR ARG", ok: false };
  }
  if (!P.inRange(x.value, -100000, 100000) || !P.inRange(y.value, -100000, 100000)) {
    return { line: "ERR ARG", ok: false };
  }
  if (!st.fits(x.value, y.value, w.value, h.value)) {
    return { line: "ERR BOUNDS", ok: false };
  }
  const frame = st.insert(tokens[1], x.value, y.value, w.value, h.value, border.value, tokens[7]);
  st.history.push({ kind: "frame", id: frame.id, before: null, extra: null });
  return { line: "OK FRAME " + frame.id, ok: true };
}

function cmdMove(st, tokens) {
  if (!P.arity(tokens, 4)) {
    return { line: "ERR ARG", ok: false };
  }
  const fid = P.parseInteger(tokens[1]);
  const dx = P.parseInteger(tokens[2]);
  const dy = P.parseInteger(tokens[3]);
  if (!fid.ok || !dx.ok || !dy.ok) {
    return { line: "ERR ARG", ok: false };
  }
  const frame = st.find(fid.value);
  if (frame === null) {
    return { line: "ERR NOTFOUND", ok: false };
  }
  const before = frame.snapshot();
  const nx = frame.x + dx.value;
  const ny = frame.y + dy.value;
  if (!st.fits(nx, ny, frame.w, frame.h)) {
    return { line: "ERR BOUNDS", ok: false };
  }
  frame.x = nx;
  frame.y = ny;
  st.history.push({ kind: "move", id: fid.value, before, extra: null });
  return { line: "OK MOVE " + fid.value + " " + nx + " " + ny, ok: true };
}

function cmdResize(st, tokens) {
  if (!P.arity(tokens, 4)) {
    return { line: "ERR ARG", ok: false };
  }
  const fid = P.parseInteger(tokens[1]);
  const w = P.parseInteger(tokens[2]);
  const h = P.parseInteger(tokens[3]);
  if (!fid.ok || !w.ok || !h.ok) {
    return { line: "ERR ARG", ok: false };
  }
  if (!P.inRange(w.value, 1, 100000) || !P.inRange(h.value, 1, 100000)) {
    return { line: "ERR ARG", ok: false };
  }
  const frame = st.find(fid.value);
  if (frame === null) {
    return { line: "ERR NOTFOUND", ok: false };
  }
  const before = frame.snapshot();
  if (!st.fits(frame.x, frame.y, w.value, h.value)) {
    return { line: "ERR BOUNDS", ok: false };
  }
  frame.w = w.value;
  frame.h = h.value;
  st.history.push({ kind: "resize", id: fid.value, before, extra: null });
  return { line: "OK RESIZE " + fid.value + " " + w.value + " " + h.value, ok: true };
}

function cmdEffect(st, tokens) {
  if (!P.arity(tokens, 3)) {
    return { line: "ERR ARG", ok: false };
  }
  const fid = P.parseInteger(tokens[1]);
  if (!fid.ok) {
    return { line: "ERR ARG", ok: false };
  }
  if (!P.inSet(tokens[2], P.EFFECTS)) {
    return { line: "ERR EFFECT", ok: false };
  }
  const frame = st.find(fid.value);
  if (frame === null) {
    return { line: "ERR NOTFOUND", ok: false };
  }
  const before = frame.snapshot();
  frame.effect = tokens[2];
  st.history.push({ kind: "effect", id: fid.value, before, extra: null });
  return { line: "OK EFFECT " + fid.value + " " + tokens[2], ok: true };
}

function cmdDelete(st, tokens) {
  if (!P.arity(tokens, 2)) {
    return { line: "ERR ARG", ok: false };
  }
  const fid = P.parseInteger(tokens[1]);
  if (!fid.ok) {
    return { line: "ERR ARG", ok: false };
  }
  const idx = st.indexOf(fid.value);
  if (idx < 0) {
    return { line: "ERR NOTFOUND", ok: false };
  }
  const frame = st.removeAt(idx);
  st.history.push({ kind: "delete", id: fid.value, before: null, extra: { frame, idx } });
  return { line: "OK DELETE " + fid.value, ok: true };
}

module.exports = {
  cmdCreate,
  cmdFrame,
  cmdMove,
  cmdResize,
  cmdEffect,
  cmdDelete,
};
