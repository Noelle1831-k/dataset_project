"use strict";

const { parseBounded, validId } = require("./parser");
const { orderForAlign } = require("./ranking");
const { Frame } = require("./store");

const COORD_LIMIT = 1000000;
const LUM_LIMIT = 10000;

function parseFrameArgs(tokens) {
  if (tokens.length !== 7) {
    return { frame: null, error: "SYNTAX" };
  }
  const fid = tokens[1];
  if (!validId(fid)) {
    return { frame: null, error: "ARG" };
  }
  const x = parseBounded(tokens[2], -COORD_LIMIT, COORD_LIMIT);
  const y = parseBounded(tokens[3], -COORD_LIMIT, COORD_LIMIT);
  const w = parseBounded(tokens[4], 1, 100000);
  const h = parseBounded(tokens[5], 1, 100000);
  const lum = parseBounded(tokens[6], 0, LUM_LIMIT);
  if (x === null || y === null || w === null || h === null || lum === null) {
    return { frame: null, error: "ARG" };
  }
  return { frame: new Frame(fid, x, y, w, h, lum), error: null };
}

function applyAdd(store, history, tokens) {
  const parsed = parseFrameArgs(tokens);
  if (parsed.error !== null) {
    return parsed.error;
  }
  const frame = parsed.frame;
  if (store.find(frame.fid) !== undefined) {
    return "DUP_ID";
  }
  if (store.isFull()) {
    return "FULL";
  }
  history.begin();
  store.insert(frame);
  history.recordAdd(frame.fid);
  return null;
}

function applyMove(store, history, tokens) {
  if (tokens.length !== 4) {
    return "SYNTAX";
  }
  if (!validId(tokens[1])) {
    return "ARG";
  }
  const dx = parseBounded(tokens[2], -COORD_LIMIT, COORD_LIMIT);
  const dy = parseBounded(tokens[3], -COORD_LIMIT, COORD_LIMIT);
  if (dx === null || dy === null) {
    return "ARG";
  }
  const frame = store.find(tokens[1]);
  if (frame === undefined) {
    return "NO_ID";
  }
  const nextX = frame.x + dx;
  const nextY = frame.y + dy;
  if (nextX < -COORD_LIMIT || nextX > COORD_LIMIT) {
    return "RANGE";
  }
  if (nextY < -COORD_LIMIT || nextY > COORD_LIMIT) {
    return "RANGE";
  }
  history.begin();
  history.recordMove(frame.fid, frame.x, frame.y);
  frame.x = nextX;
  frame.y = nextY;
  return null;
}

function applyExpose(store, history, tokens) {
  if (tokens.length !== 3) {
    return "SYNTAX";
  }
  if (!validId(tokens[1])) {
    return "ARG";
  }
  const delta = parseBounded(tokens[2], -LUM_LIMIT, LUM_LIMIT);
  if (delta === null) {
    return "ARG";
  }
  const frame = store.find(tokens[1]);
  if (frame === undefined) {
    return "NO_ID";
  }
  let nextLum = frame.lum + delta;
  if (nextLum < 0) {
    nextLum = 0;
  } else if (nextLum > LUM_LIMIT) {
    nextLum = LUM_LIMIT;
  }
  if (nextLum !== frame.lum) {
    history.begin();
    history.recordLum(frame.fid, frame.lum);
    frame.lum = nextLum;
  }
  return null;
}

function alignFrames(store, history, tolerance) {
  const ordered = orderForAlign(store);
  if (ordered.length === 0) {
    return [0, 0, 0, 0];
  }
  const plan = [];
  let seams = 0;
  let cursor = ordered[0].x + ordered[0].w;
  for (let index = 1; index < ordered.length; index += 1) {
    const frame = ordered[index];
    const gap = frame.x - cursor;
    let target = frame.x;
    if (gap < 0) {
      target = cursor;
      plan.push([frame, target]);
    } else if (gap > tolerance) {
      seams += 1;
    }
    cursor = target + frame.w;
  }
  let totalShift = 0;
  if (plan.length > 0) {
    history.begin();
    for (const entry of plan) {
      const frame = entry[0];
      const target = entry[1];
      totalShift += target - frame.x;
      history.recordMove(frame.fid, frame.x, frame.y);
      frame.x = target;
    }
  }
  return [plan.length, totalShift, seams, store.spanWidth()];
}

module.exports = {
  COORD_LIMIT,
  LUM_LIMIT,
  parseFrameArgs,
  applyAdd,
  applyMove,
  applyExpose,
  alignFrames,
};
