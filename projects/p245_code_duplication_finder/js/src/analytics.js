"use strict";

const ranking = require("./ranking");
const store = require("./store");

function sameTokens(left, right) {
  if (left.length !== right.length) {
    return false;
  }
  for (let index = 0; index < left.length; index += 1) {
    if (left[index] !== right[index]) {
      return false;
    }
  }
  return true;
}

function statsLines(state) {
  const blocks = store.blocksById(state);
  const count = blocks.length;
  if (count === 0) {
    console.log("STATS blocks=0 files=0 tokens=0 avg_tokens=0 avg_line=0 max_tokens=0 exact_pairs=0 near_pairs=0");
    console.log("END 1");
    return;
  }
  let totalTokens = 0;
  let totalLine = 0;
  let maxTokens = 0;
  const files = new Set();
  for (const block of blocks) {
    const size = block.tokens.length;
    totalTokens += size;
    totalLine += block.line;
    if (size > maxTokens) {
      maxTokens = size;
    }
    files.add(block.file);
  }
  let exactPairs = 0;
  let nearPairs = 0;
  for (let i = 0; i < count; i += 1) {
    for (let j = i + 1; j < count; j += 1) {
      if (sameTokens(blocks[i].tokens, blocks[j].tokens)) {
        exactPairs += 1;
      }
      const sim = ranking.similarity(blocks[i].tokens, blocks[j].tokens);
      if (sim.score >= ranking.NEAR_BP) {
        nearPairs += 1;
      }
    }
  }
  const avgTokens = Math.floor(totalTokens / count);
  const avgLine = Math.floor(totalLine / count);
  console.log(
    `STATS blocks=${count} files=${files.size} tokens=${totalTokens} avg_tokens=${avgTokens} ` +
    `avg_line=${avgLine} max_tokens=${maxTokens} exact_pairs=${exactPairs} near_pairs=${nearPairs}`
  );
  console.log("END 1");
}

module.exports = { sameTokens, statsLines };
