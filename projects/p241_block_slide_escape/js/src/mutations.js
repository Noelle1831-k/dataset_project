"use strict";

const history = require("./history");
const ranking = require("./ranking");
const store = require("./store");

function statusGuard(state) {
  return state.status !== "ACTIVE" ? "ERR STATE" : null;
}

function addBlock(state, bid, r, c, w, h) {
  const guard = statusGuard(state);
  if (guard) {
    return guard;
  }
  if (Object.prototype.hasOwnProperty.call(state.blocks, bid)) {
    return "ERR DUP_BLOCK";
  }
  if (w < 1 || h < 1 || r < 0 || c < 0) {
    return "ERR ARG";
  }
  if (r + h > state.rows || c + w > state.cols) {
    return "ERR BLOCK_BOUNDS";
  }
  if (!store.rectFree(state, r, c, w, h, null, true)) {
    return "ERR BLOCK_OVERLAP";
  }
  history.pushSnapshot(state);
  state.blocks[bid] = { r, c, w, h };
  return null;
}

function deleteBlock(state, bid) {
  const guard = statusGuard(state);
  if (guard) {
    return guard;
  }
  if (!Object.prototype.hasOwnProperty.call(state.blocks, bid)) {
    return "ERR NO_BLOCK";
  }
  history.pushSnapshot(state);
  delete state.blocks[bid];
  return null;
}

function slideReason(state, bid, r, c, w, h) {
  if (r < 0 || c < 0 || r + h > state.rows || c + w > state.cols) {
    return "ERR BLOCK_BOUNDS";
  }
  for (let rr = r; rr < r + h; rr += 1) {
    for (let cc = c; cc < c + w; cc += 1) {
      if (state.exit[0] === rr && state.exit[1] === cc) {
        return "ERR BLOCK_EXIT";
      }
      if (state.player[0] === rr && state.player[1] === cc) {
        return "ERR BLOCK_PLAYER";
      }
      const other = store.blockAt(state, rr, cc);
      if (other !== null && other !== bid) {
        return "ERR BLOCK_COLLISION";
      }
    }
  }
  return null;
}

function slideBlock(state, bid, dr, dc, steps) {
  const guard = statusGuard(state);
  if (guard) {
    return guard;
  }
  const block = state.blocks[bid];
  if (!block) {
    return "ERR NO_BLOCK";
  }
  let r = block.r;
  let c = block.c;
  for (let i = 0; i < steps; i += 1) {
    const reason = slideReason(state, bid, r + dr, c + dc, block.w, block.h);
    if (reason) {
      return reason;
    }
    r += dr;
    c += dc;
  }
  history.pushSnapshot(state);
  block.r = r;
  block.c = c;
  state.slides += 1;
  state.ticks += steps;
  state.stats.slides += 1;
  return null;
}

function movePlayer(state, dr, dc) {
  const guard = statusGuard(state);
  if (guard) {
    return guard;
  }
  const nr = state.player[0] + dr;
  const nc = state.player[1] + dc;
  if (!store.inBounds(state, nr, nc)) {
    return "ERR BOUNDS";
  }
  if (store.blockAt(state, nr, nc) !== null) {
    return "ERR BLOCKED";
  }
  history.pushSnapshot(state);
  state.player = [nr, nc];
  state.moves += 1;
  state.ticks += 1;
  state.stats.moves += 1;
  if (state.player[0] === state.exit[0] && state.player[1] === state.exit[1]) {
    state.status = "ESCAPED";
    if (ranking.recordEscape(state)) {
      state.stats.escaped += 1;
    }
  }
  return null;
}

module.exports = { addBlock, deleteBlock, slideBlock, movePlayer };
