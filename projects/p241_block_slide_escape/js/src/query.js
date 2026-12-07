"use strict";

const store = require("./store");

function summary(state) {
  return "STATE level=" + state.level + " rows=" + state.rows + " cols=" + state.cols +
    " player=" + state.player[0] + "," + state.player[1] +
    " exit=" + state.exit[0] + "," + state.exit[1] +
    " status=" + state.status + " blocks=" + Object.keys(state.blocks).length +
    " moves=" + state.moves + " slides=" + state.slides +
    " ticks=" + state.ticks + " history=" + state.history.length;
}

function blockInfo(state, bid) {
  if (!Object.prototype.hasOwnProperty.call(state.blocks, bid)) {
    return null;
  }
  const block = state.blocks[bid];
  return "STATE BLOCK id=" + bid + " r=" + block.r + " c=" + block.c +
    " w=" + block.w + " h=" + block.h;
}

function cellInfo(state, r, c) {
  let tile = "EMPTY";
  if (!store.inBounds(state, r, c)) {
    tile = "OUT";
  } else if (state.player[0] === r && state.player[1] === c) {
    tile = "PLAYER";
  } else if (store.blockAt(state, r, c) !== null) {
    tile = "BLOCK";
  } else if (state.exit[0] === r && state.exit[1] === c) {
    tile = "EXIT";
  }
  return "STATE CELL r=" + r + " c=" + c + " tile=" + tile;
}

module.exports = { summary, blockInfo, cellInfo };
