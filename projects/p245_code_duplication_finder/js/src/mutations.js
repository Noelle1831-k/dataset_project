"use strict";

const history = require("./history");
const store = require("./store");

function makeBlock(blockId, fileName, lineNo, tokens) {
  return { id: blockId, file: fileName, line: lineNo, tokens: tokens.slice() };
}

function addBlock(state, blockId, fileName, lineNo, tokens) {
  if (store.findBlock(state, blockId) !== undefined) {
    return "ERR DUP_ID";
  }
  const block = makeBlock(blockId, fileName, lineNo, tokens);
  if (!store.insertBlock(state, block)) {
    return "ERR CAPACITY";
  }
  history.record(state, store.ADD, block);
  return null;
}

function updateBlock(state, blockId, fileName, lineNo, tokens) {
  const old = store.findBlock(state, blockId);
  if (old === undefined) {
    return "ERR NOT_FOUND";
  }
  const changed = makeBlock(blockId, fileName, lineNo, tokens);
  history.record(state, store.UPDATE, old);
  store.replaceBlock(state, changed);
  return null;
}

function deleteBlock(state, blockId) {
  const old = store.findBlock(state, blockId);
  if (old === undefined) {
    return "ERR NOT_FOUND";
  }
  const saved = store.cloneBlock(old);
  store.removeBlock(state, blockId);
  history.record(state, store.DELETE, saved);
  return null;
}

module.exports = { makeBlock, addBlock, updateBlock, deleteBlock };
