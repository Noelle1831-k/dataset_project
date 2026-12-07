"use strict";

const store = require("./store");
const parser = require("./parser");

const MAX_HISTORY = 64;

function push(state, stack) {
  if (stack.length >= MAX_HISTORY) {
    stack.shift();
  }
  stack.push(store.cloneState(state));
  return stack.length;
}

function depth(stack) {
  return stack.length;
}

function undo(state, stack, count) {
  let used = 0;
  while (used < count && stack.length > 0) {
    const snap = stack.pop();
    const keys = Object.keys(state);
    for (let i = 0; i < keys.length; i += 1) {
      delete state[keys[i]];
    }
    Object.assign(state, store.cloneState(snap));
    used += 1;
  }
  return used;
}

function cmdUndo(state, toks, stack) {
  if (toks.length !== 2) {
    return ["ERR SYNTAX"];
  }
  const count = parser.parseRange(toks[1], 1, 32);
  if (!count.ok) {
    return ["ERR DOMAIN"];
  }
  if (depth(stack) === 0) {
    return ["ERR STATE"];
  }
  const used = undo(state, stack, count.value);
  return ["OK UNDO " + used + " tick " + state.tick];
}

function isMutating(command) {
  if (command === "RECRUIT" || command === "TARGET") {
    return true;
  }
  return command === "PLAN" || command === "STEP";
}

module.exports = { MAX_HISTORY, push, depth, undo, cmdUndo, isMutating };
