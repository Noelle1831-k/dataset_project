"use strict";

const domain = require("./domain");

function createRegistry() {
  const state = {
    clips: {},
    rows: 1,
    cols: 1,
    cells: {},
  };

  function capacity() {
    return domain.capacity(state.rows, state.cols);
  }

  function clipCount() {
    return Object.keys(state.clips).length;
  }

  function cellCount() {
    return Object.keys(state.cells).length;
  }

  function hasClip(clipId) {
    return Object.prototype.hasOwnProperty.call(state.clips, clipId);
  }

  function getClip(clipId) {
    return hasClip(clipId) ? state.clips[clipId] : null;
  }

  function getClips() {
    return state.clips;
  }

  function addClip(clip) {
    state.clips[clip.clipId] = clip;
  }

  function getCells() {
    return state.cells;
  }

  function cellOf(clipId) {
    const keys = Object.keys(state.cells);
    for (let i = 0; i < keys.length; i += 1) {
      const index = Number(keys[i]);
      if (state.cells[index] === clipId) {
        return index;
      }
    }
    return null;
  }

  function dropClip(clipId) {
    if (!hasClip(clipId)) {
      return false;
    }
    delete state.clips[clipId];
    const keys = Object.keys(state.cells);
    for (let i = 0; i < keys.length; i += 1) {
      const index = Number(keys[i]);
      if (state.cells[index] === clipId) {
        delete state.cells[index];
      }
    }
    return true;
  }

  function place(index, clipId) {
    const previous = cellOf(clipId);
    if (previous !== null && previous !== index) {
      delete state.cells[previous];
    }
    state.cells[index] = clipId;
    return previous;
  }

  function clearCell(index) {
    if (Object.prototype.hasOwnProperty.call(state.cells, index)) {
      delete state.cells[index];
    }
  }

  function resize(rows, cols) {
    state.rows = rows;
    state.cols = cols;
    const limit = capacity();
    const keys = Object.keys(state.cells);
    let dropped = 0;
    for (let i = 0; i < keys.length; i += 1) {
      const index = Number(keys[i]);
      if (index >= limit) {
        delete state.cells[index];
        dropped += 1;
      }
    }
    return dropped;
  }

  function snapshot() {
    return {
      clips: Object.assign({}, state.clips),
      rows: state.rows,
      cols: state.cols,
      cells: Object.assign({}, state.cells),
    };
  }

  function restore(snapshotValue) {
    state.clips = Object.assign({}, snapshotValue.clips);
    state.rows = snapshotValue.rows;
    state.cols = snapshotValue.cols;
    state.cells = Object.assign({}, snapshotValue.cells);
  }

  return {
    capacity,
    clipCount,
    cellCount,
    hasClip,
    getClip,
    getClips,
    getCells,
    addClip,
    cellOf,
    dropClip,
    place,
    clearCell,
    resize,
    snapshot,
    restore,
  };
}

module.exports = { createRegistry };
