"use strict";

const P = require("./parser");
const history = require("./history");
const store = require("./store");

function canvas(state, tokens) {
  if (!P.argcIs(tokens, [3])) {
    return ["ERR E_SYNTAX"];
  }
  const cw = P.toInt(tokens[1]);
  const ch = P.toInt(tokens[2]);
  if (cw === null || ch === null) {
    return ["ERR E_ARG"];
  }
  if (!P.inRange(cw, 1, store.MAX_W) || !P.inRange(ch, 1, store.MAX_H)) {
    return ["ERR E_ARG"];
  }
  store.resetState(state, cw, ch);
  return ["OK CANVAS " + cw + " " + ch];
}

function addPhoto(state, tokens) {
  if (!P.argcIs(tokens, [4, 6])) {
    return ["ERR E_SYNTAX"];
  }
  const pid = tokens[1];
  if (!P.validId(pid)) {
    return ["ERR E_ID"];
  }
  if (!state.ready) {
    return ["ERR E_STATE"];
  }
  const w = P.toInt(tokens[2]);
  const h = P.toInt(tokens[3]);
  if (w === null || h === null) {
    return ["ERR E_ARG"];
  }
  if (w < 1 || h < 1) {
    return ["ERR E_ARG"];
  }
  if (w > state.cw || h > state.ch) {
    return ["ERR E_BOUNDS"];
  }
  if (store.itemCount(state) >= store.MAX_PHOTOS) {
    return ["ERR E_LIMIT"];
  }
  if (store.findIndex(state, pid) >= 0) {
    return ["ERR E_DUP"];
  }
  let x;
  let y;
  if (tokens.length === 6) {
    x = P.toInt(tokens[4]);
    y = P.toInt(tokens[5]);
    if (x === null || y === null) {
      return ["ERR E_ARG"];
    }
    if (x < 0 || y < 0 || x + w > state.cw || y + h > state.ch) {
      return ["ERR E_BOUNDS"];
    }
    if (store.overlaps(state, x, y, w, h, null)) {
      return ["ERR E_OVERLAP"];
    }
  } else {
    const spot = store.fitPosition(state, w, h);
    if (spot === null) {
      return ["ERR E_FIT"];
    }
    x = spot[0];
    y = spot[1];
  }
  history.push(state);
  store.appendItem(state, store.makeItem(pid, x, y, w, h));
  return ["OK ADD " + pid + " " + x + " " + y];
}

function movePhoto(state, tokens) {
  if (!P.argcIs(tokens, [4, 6])) {
    return ["ERR E_SYNTAX"];
  }
  const pid = tokens[1];
  if (!P.validId(pid)) {
    return ["ERR E_ID"];
  }
  if (!state.ready) {
    return ["ERR E_STATE"];
  }
  const idx = store.findIndex(state, pid);
  if (idx < 0) {
    return ["ERR E_MISSING"];
  }
  const item = state.items[idx];
  const x = P.toInt(tokens[2]);
  const y = P.toInt(tokens[3]);
  if (x === null || y === null) {
    return ["ERR E_ARG"];
  }
  let w = item.w;
  let h = item.h;
  if (tokens.length === 6) {
    const nw = P.toInt(tokens[4]);
    const nh = P.toInt(tokens[5]);
    if (nw === null || nh === null) {
      return ["ERR E_ARG"];
    }
    if (nw < 1 || nh < 1) {
      return ["ERR E_ARG"];
    }
    w = nw;
    h = nh;
  }
  if (x < 0 || y < 0 || x + w > state.cw || y + h > state.ch) {
    return ["ERR E_BOUNDS"];
  }
  if (store.overlaps(state, x, y, w, h, pid)) {
    return ["ERR E_OVERLAP"];
  }
  history.push(state);
  item.x = x;
  item.y = y;
  item.w = w;
  item.h = h;
  return ["OK MOVE " + pid + " " + x + " " + y + " " + w + " " + h];
}

function stylePhoto(state, tokens) {
  if (!P.argcIs(tokens, [4])) {
    return ["ERR E_SYNTAX"];
  }
  const pid = tokens[1];
  if (!P.validId(pid)) {
    return ["ERR E_ID"];
  }
  if (!state.ready) {
    return ["ERR E_STATE"];
  }
  const border = P.toInt(tokens[2]);
  const effect = P.toInt(tokens[3]);
  if (border === null || effect === null) {
    return ["ERR E_ARG"];
  }
  if (!P.inRange(border, 0, store.MAX_BORDER)) {
    return ["ERR E_ARG"];
  }
  if (!P.inRange(effect, 0, store.MAX_EFFECT)) {
    return ["ERR E_ARG"];
  }
  const idx = store.findIndex(state, pid);
  if (idx < 0) {
    return ["ERR E_MISSING"];
  }
  history.push(state);
  const item = state.items[idx];
  item.border = border;
  item.effect = effect;
  return ["OK STYLE " + pid + " " + border + " " + effect];
}

function removePhoto(state, tokens) {
  if (!P.argcIs(tokens, [2])) {
    return ["ERR E_SYNTAX"];
  }
  const pid = tokens[1];
  if (!P.validId(pid)) {
    return ["ERR E_ID"];
  }
  if (!state.ready) {
    return ["ERR E_STATE"];
  }
  const idx = store.findIndex(state, pid);
  if (idx < 0) {
    return ["ERR E_MISSING"];
  }
  history.push(state);
  store.removeAt(state, idx);
  return ["OK REMOVE " + pid];
}

const HANDLERS = {
  CANVAS: canvas,
  ADD: addPhoto,
  MOVE: movePhoto,
  STYLE: stylePhoto,
  REMOVE: removePhoto,
};

function apply(state, cmd, tokens) {
  const handler = HANDLERS[cmd];
  if (handler === undefined) {
    return null;
  }
  return handler(state, tokens);
}

module.exports = { apply, HANDLERS };
