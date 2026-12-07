"use strict";

const history = require("./history");
const px = require("./parser");
const st = require("./store");

function err(code) {
  return "ERR " + code;
}

function cmdConfig(store, hist, tokens) {
  if (tokens.length !== 4) {
    return [err("ARGS")];
  }
  const target = px.classifyInt(tokens[1], 1, px.MAX_MS);
  if (target.code !== "OK") {
    return [err(target.code)];
  }
  const maxc = px.classifyInt(tokens[2], 1, px.MAX_CLIPS_LIMIT);
  if (maxc.code !== "OK") {
    return [err(maxc.code)];
  }
  const mins = px.classifyInt(tokens[3], 0, px.MAX_SCORE);
  if (mins.code !== "OK") {
    return [err(mins.code)];
  }
  history.push(store, hist);
  st.setConfig(store, target.value, maxc.value, mins.value);
  return ["OK CONFIG " + target.value + " " + maxc.value + " " + mins.value];
}

function cmdAdd(store, hist, tokens) {
  if (tokens.length !== 5) {
    return [err("ARGS")];
  }
  const cid = tokens[1];
  if (!px.validId(cid)) {
    return [err("ID")];
  }
  const start = px.classifyInt(tokens[2], 0, px.MAX_MS);
  if (start.code !== "OK") {
    return [err(start.code)];
  }
  const end = px.classifyInt(tokens[3], 1, px.MAX_MS);
  if (end.code !== "OK") {
    return [err(end.code)];
  }
  if (end.value <= start.value) {
    return [err("RANGE")];
  }
  const score = px.classifyInt(tokens[4], 0, px.MAX_SCORE);
  if (score.code !== "OK") {
    return [err(score.code)];
  }
  if (st.hasClip(store, cid)) {
    return [err("DUPLICATE")];
  }
  if (st.clipCount(store) >= st.CAPACITY) {
    return [err("CAP")];
  }
  history.push(store, hist);
  st.putClip(store, { id: cid, start: start.value, end: end.value, score: score.value });
  return ["OK ADD " + cid + " " + st.clipCount(store)];
}

function cmdUpdate(store, hist, tokens) {
  if (tokens.length !== 3) {
    return [err("ARGS")];
  }
  const cid = tokens[1];
  if (!px.validId(cid)) {
    return [err("ID")];
  }
  const score = px.classifyInt(tokens[2], 0, px.MAX_SCORE);
  if (score.code !== "OK") {
    return [err(score.code)];
  }
  const clip = st.getClip(store, cid);
  if (clip === null) {
    return [err("NOTFOUND")];
  }
  history.push(store, hist);
  clip.score = score.value;
  return ["OK UPDATE " + cid + " " + score.value + " " + st.clipCount(store)];
}

function cmdDel(store, hist, tokens) {
  if (tokens.length !== 2) {
    return [err("ARGS")];
  }
  const cid = tokens[1];
  if (!px.validId(cid)) {
    return [err("ID")];
  }
  if (!st.hasClip(store, cid)) {
    return [err("NOTFOUND")];
  }
  history.push(store, hist);
  st.dropClip(store, cid);
  return ["OK DEL " + cid + " " + st.clipCount(store)];
}

module.exports = {
  err: err,
  cmdConfig: cmdConfig,
  cmdAdd: cmdAdd,
  cmdUpdate: cmdUpdate,
  cmdDel: cmdDel
};
