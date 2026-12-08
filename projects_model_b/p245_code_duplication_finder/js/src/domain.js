"use strict";

const MIN_BLOCK = 2;
const DEFAULT_MIN_BLOCK = 3;
const MAX_MIN_BLOCK = 32;
const MAX_TOKENS = 64;
const MAX_FILES = 40;
const MAX_BLOCK_RECORDS = 4096;
const MAX_HISTORY = 256;
const MAX_TOKEN_POOL = 2048;

function makeSourceFile(name, tokenIds) {
  if (tokenIds.length < 1 || tokenIds.length > MAX_TOKENS) {
    throw new Error("token count out of range");
  }
  return { name, tokenIds: tokenIds.slice() };
}

function makeBlock(length, aName, aLine, bName, bLine, firstToken) {
  return {
    length, aName, aLine, bName, bLine, firstToken,
    render() {
      return `BLOCK len=${this.length} a=${this.aName}:${this.aLine} ` +
        `b=${this.bName}:${this.bLine} first=${this.firstToken}`;
    },
  };
}

function compareBlocks(left, right) {
  if (left.length !== right.length) return right.length - left.length;
  if (left.aName !== right.aName) return left.aName < right.aName ? -1 : 1;
  if (left.aLine !== right.aLine) return left.aLine - right.aLine;
  if (left.bName !== right.bName) return left.bName < right.bName ? -1 : 1;
  return left.bLine - right.bLine;
}

function boundedBlockSize(value) {
  if (value < MIN_BLOCK) return MIN_BLOCK;
  if (value > MAX_MIN_BLOCK) return MAX_MIN_BLOCK;
  return value;
}

module.exports = {
  MIN_BLOCK, DEFAULT_MIN_BLOCK, MAX_MIN_BLOCK, MAX_TOKENS, MAX_FILES,
  MAX_BLOCK_RECORDS, MAX_HISTORY, MAX_TOKEN_POOL, makeSourceFile, makeBlock,
  compareBlocks, boundedBlockSize,
};
