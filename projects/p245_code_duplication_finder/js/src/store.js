"use strict";

const MAX_BLOCKS = 256;
const MAX_HISTORY = 100;
const ADD = "ADD";
const UPDATE = "UPDATE";
const DELETE = "DELETE";

function newStore() {
  return { blocks: new Map(), history: [] };
}

function cloneBlock(block) {
  return {
    id: block.id,
    file: block.file,
    line: block.line,
    tokens: block.tokens.slice(),
  };
}

function blockCount(store) {
  return store.blocks.size;
}

function findBlock(store, blockId) {
  return store.blocks.get(blockId);
}

function insertBlock(store, block) {
  if (store.blocks.size >= MAX_BLOCKS) {
    return false;
  }
  store.blocks.set(block.id, block);
  return true;
}

function removeBlock(store, blockId) {
  if (!store.blocks.has(blockId)) {
    return false;
  }
  store.blocks.delete(blockId);
  return true;
}

function replaceBlock(store, block) {
  store.blocks.set(block.id, block);
  return true;
}

function blocksById(store) {
  return Array.from(store.blocks.values()).sort((left, right) => left.id - right.id);
}

module.exports = {
  MAX_BLOCKS, MAX_HISTORY, ADD, UPDATE, DELETE,
  newStore, cloneBlock, blockCount, findBlock, insertBlock, removeBlock,
  replaceBlock, blocksById,
};
