"use strict";

const UNDO_MAX = 64;

function capture(state) {
  const clone = [];
  for (const item of state.shapes) {
    clone.push(item.slice());
  }
  return { grid: state.grid, shapes: clone };
}

function push(state, name) {
  state.undo.push({ name: name, frame: capture(state) });
  if (state.undo.length > UNDO_MAX) {
    state.undo.shift();
  }
  return state.undo.length;
}

function depth(state) {
  return state.undo.length;
}

function restore(state, frame) {
  state.grid = frame.grid;
  const shapes = [];
  for (const item of frame.shapes) {
    shapes.push(item.slice());
  }
  state.shapes = shapes;
}

function undo(state) {
  if (state.undo.length === 0) {
    return null;
  }
  const entry = state.undo.pop();
  restore(state, entry.frame);
  return entry.name;
}

function peekName(state) {
  if (state.undo.length === 0) {
    return "";
  }
  return state.undo[state.undo.length - 1].name;
}

module.exports = { UNDO_MAX, capture, push, depth, restore, undo, peekName };
