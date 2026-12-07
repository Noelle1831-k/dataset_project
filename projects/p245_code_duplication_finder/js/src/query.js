"use strict";

const store = require("./store");

function matches(block, prefix, minLine, maxLine) {
  if (block.line < minLine || block.line > maxLine) {
    return false;
  }
  if (prefix !== "*" && !block.file.startsWith(prefix)) {
    return false;
  }
  return true;
}

function formatBlock(block) {
  return `BLOCK ${block.id} ${block.file} ${block.line} ${block.tokens.length} ${block.tokens.join(",")}`;
}

function compareBlocks(left, right) {
  if (left.line !== right.line) {
    return left.line - right.line;
  }
  if (left.file !== right.file) {
    return left.file < right.file ? -1 : 1;
  }
  return left.id - right.id;
}

function listBlocks(state, prefix, minLine, maxLine) {
  const chosen = store.blocksById(state).filter((block) => matches(block, prefix, minLine, maxLine));
  chosen.sort(compareBlocks);
  const lines = chosen.map(formatBlock);
  lines.push(`END ${chosen.length}`);
  return lines;
}

module.exports = { matches, formatBlock, listBlocks };
