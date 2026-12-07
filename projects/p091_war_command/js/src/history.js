"use strict";

const parser = require("./parser");
const store = require("./store");

const MAX_UNDO = 32;

function push(game) {
  const stack = game.undo;
  stack.push(store.cloneState(game.state));
  if (stack.length > MAX_UNDO) {
    stack.shift();
  }
  return stack.length;
}

function depth(game) {
  return game.undo.length;
}

function clear(game) {
  game.undo = [];
}

function undo(game) {
  const state = game.state;
  if (!state.inited) {
    return [parser.error("NOT_INIT")];
  }
  const stack = game.undo;
  if (stack.length === 0) {
    return [parser.error("NO_UNDO")];
  }
  game.state = stack.pop();
  return ["OK UNDO " + stack.length];
}

module.exports = { MAX_UNDO, push, depth, clear, undo };
