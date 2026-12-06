"use strict";

const MAX_PHOTOS = 64;
const MAX_W = 80;
const MAX_H = 40;
const MAX_BORDER = 8;
const MAX_EFFECT = 3;

function newState() {
  return { ready: false, cw: 0, ch: 0, items: [], hist: [] };
}

function resetState(state, cw, ch) {
  state.ready = true;
  state.cw = cw;
  state.ch = ch;
  state.items = [];
  state.hist = [];
}

function itemCount(state) {
  return state.items.length;
}

function findIndex(state, pid) {
  let i = 0;
  while (i < state.items.length) {
    if (state.items[i].id === pid) {
      return i;
    }
    i += 1;
  }
  return -1;
}

function overlaps(state, x, y, w, h, ignoreId) {
  const items = state.items;
  let i = 0;
  while (i < items.length) {
    const it = items[i];
    if (it.id !== ignoreId) {
      if (x < it.x + it.w && it.x < x + w) {
        if (y < it.y + it.h && it.y < y + h) {
          return true;
        }
      }
    }
    i += 1;
  }
  return false;
}

function fitPosition(state, w, h) {
  const cw = state.cw;
  const ch = state.ch;
  let yy = 0;
  while (yy < ch) {
    if (yy + h > ch) {
      break;
    }
    let xx = 0;
    while (xx < cw) {
      if (xx + w > cw) {
        break;
      }
      if (!overlaps(state, xx, yy, w, h, null)) {
        return [xx, yy];
      }
      xx += 1;
    }
    yy += 1;
  }
  return null;
}

function makeItem(pid, x, y, w, h) {
  return { id: pid, x, y, w, h, border: 0, effect: 0 };
}

function appendItem(state, item) {
  state.items.push(item);
  return state.items.length - 1;
}

function removeAt(state, idx) {
  return state.items.splice(idx, 1)[0];
}

function cloneItems(state) {
  return state.items.map((it) => ({ ...it }));
}

function restoreItems(state, snaps) {
  state.items = snaps.map((it) => ({ ...it }));
}

module.exports = {
  MAX_PHOTOS,
  MAX_W,
  MAX_H,
  MAX_BORDER,
  MAX_EFFECT,
  newState,
  resetState,
  itemCount,
  findIndex,
  overlaps,
  fitPosition,
  makeItem,
  appendItem,
  removeAt,
  cloneItems,
  restoreItems,
};
