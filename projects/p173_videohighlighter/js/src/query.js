"use strict";

const px = require("./parser");
const st = require("./store");

function compareIds(a, b) {
  if (a < b) {
    return -1;
  }
  if (a > b) {
    return 1;
  }
  return 0;
}

function sortedIds(store) {
  const ids = st.clipIds(store);
  ids.sort(compareIds);
  return ids;
}

function clipLine(clip) {
  return "C " + clip.id + " " + clip.start + " " + clip.end + " " + clip.score;
}

function cmdList(store, tokens) {
  let lo = 0;
  let hi = px.MAX_SCORE;
  if (tokens.length === 3) {
    const boundLo = px.classifyInt(tokens[1], 0, px.MAX_SCORE);
    if (boundLo.code !== "OK") {
      return ["ERR " + boundLo.code];
    }
    const boundHi = px.classifyInt(tokens[2], 0, px.MAX_SCORE);
    if (boundHi.code !== "OK") {
      return ["ERR " + boundHi.code];
    }
    if (boundLo.value > boundHi.value) {
      return ["ERR RANGE"];
    }
    lo = boundLo.value;
    hi = boundHi.value;
  } else if (tokens.length !== 1) {
    return ["ERR ARGS"];
  }
  const rows = [];
  for (const cid of sortedIds(store)) {
    const clip = st.getClip(store, cid);
    if (clip.score < lo || clip.score > hi) {
      continue;
    }
    rows.push(clipLine(clip));
  }
  const lines = ["LIST " + rows.length];
  for (const row of rows) {
    lines.push(row);
  }
  return lines;
}

module.exports = {
  compareIds: compareIds,
  sortedIds: sortedIds,
  clipLine: clipLine,
  cmdList: cmdList
};
