"use strict";

const LEVELS = {
  1: { rows: 5, cols: 5, exit: [4, 4], blocks: { B1: [0, 1, 3, 1], B2: [4, 3, 1, 1] } },
  2: { rows: 6, cols: 6, exit: [5, 5], blocks: { B1: [0, 1, 4, 1], B2: [2, 4, 1, 2], B3: [4, 1, 3, 1] } },
  3: { rows: 7, cols: 7, exit: [6, 6], blocks: {
    B1: [0, 1, 5, 1], B2: [1, 5, 1, 4], B3: [4, 1, 1, 3], B4: [5, 2, 1, 2],
  } },
};

function makeState() {
  return {
    level: 0, rows: 0, cols: 0, player: [0, 0], exit: [0, 0],
    blocks: {}, status: "IDLE", moves: 0, slides: 0, ticks: 0,
    runId: 0, nextRun: 1, history: [], records: [],
    stats: { runs: 0, escaped: 0, moves: 0, slides: 0, undos: 0, failed: 0 },
  };
}

function resetState(state, level) {
  const spec = LEVELS[level];
  state.level = level;
  state.rows = spec.rows;
  state.cols = spec.cols;
  state.player = [0, 0];
  state.exit = spec.exit.slice();
  state.status = "ACTIVE";
  state.moves = 0;
  state.slides = 0;
  state.ticks = 0;
  state.runId = state.nextRun;
  state.nextRun += 1;
  state.history = [];
  state.blocks = {};
  for (const bid of Object.keys(spec.blocks)) {
    const rect = spec.blocks[bid];
    state.blocks[bid] = { r: rect[0], c: rect[1], w: rect[2], h: rect[3] };
  }
  state.stats.runs += 1;
}

function inBounds(state, r, c) {
  return r >= 0 && r < state.rows && c >= 0 && c < state.cols;
}

function blockAt(state, r, c) {
  for (const bid of Object.keys(state.blocks)) {
    const block = state.blocks[bid];
    if (r >= block.r && r < block.r + block.h && c >= block.c && c < block.c + block.w) {
      return bid;
    }
  }
  return null;
}

function rectFree(state, r, c, w, h, ignoreId, avoidPlayer) {
  if (r < 0 || c < 0 || r + h > state.rows || c + w > state.cols) {
    return false;
  }
  for (let rr = r; rr < r + h; rr += 1) {
    for (let cc = c; cc < c + w; cc += 1) {
      if (avoidPlayer && state.player[0] === rr && state.player[1] === cc) {
        return false;
      }
      if (state.exit[0] === rr && state.exit[1] === cc) {
        return false;
      }
      const found = blockAt(state, rr, cc);
      if (found !== null && found !== ignoreId) {
        return false;
      }
    }
  }
  return true;
}

function copyBlocks(blocks) {
  const result = {};
  for (const bid of Object.keys(blocks)) {
    const block = blocks[bid];
    result[bid] = { r: block.r, c: block.c, w: block.w, h: block.h };
  }
  return result;
}

function snapshotCore(state) {
  return {
    level: state.level, rows: state.rows, cols: state.cols,
    player: state.player.slice(), exit: state.exit.slice(),
    blocks: copyBlocks(state.blocks), status: state.status,
    moves: state.moves, slides: state.slides, ticks: state.ticks, runId: state.runId,
  };
}

function restoreCore(state, snap) {
  state.level = snap.level;
  state.rows = snap.rows;
  state.cols = snap.cols;
  state.player = snap.player.slice();
  state.exit = snap.exit.slice();
  state.blocks = copyBlocks(snap.blocks);
  state.status = snap.status;
  state.moves = snap.moves;
  state.slides = snap.slides;
  state.ticks = snap.ticks;
  state.runId = snap.runId;
}

module.exports = { LEVELS, makeState, resetState, inBounds, blockAt, rectFree, snapshotCore, restoreCore };
