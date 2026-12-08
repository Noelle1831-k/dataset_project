"use strict";

const { makeBlock, compareBlocks } = require("./domain");

function detectBlocks(files, minLen, limit, wordOf) {
  const blocks = [];
  let truncated = false;
  for (let left = 0; left < files.length; left += 1) {
    const aName = files[left].name;
    const aIds = files[left].ids;
    for (let right = left + 1; right < files.length; right += 1) {
      const bName = files[right].name;
      const bIds = files[right].ids;
      for (let p = 0; p < aIds.length; p += 1) {
        for (let q = 0; q < bIds.length; q += 1) {
          if (aIds[p] !== bIds[q]) continue;
          if (p > 0 && q > 0 && aIds[p - 1] === bIds[q - 1]) continue;
          let run = 1;
          while (p + run < aIds.length && q + run < bIds.length &&
                 aIds[p + run] === bIds[q + run]) {
            run += 1;
          }
          if (run < minLen) continue;
          if (blocks.length >= limit) {
            truncated = true;
            continue;
          }
          blocks.push(makeBlock(run, aName, p + 1, bName, q + 1, wordOf(aIds[p])));
        }
      }
    }
  }
  return { blocks, truncated };
}

function filterBlocks(blocks, name, minLen) {
  return blocks
    .filter((block) => block.length >= minLen &&
      (block.aName === name || block.bName === name))
    .sort(compareBlocks);
}

function topBlocks(blocks, top) {
  return blocks.slice().sort(compareBlocks).slice(0, top);
}

module.exports = { detectBlocks, filterBlocks, topBlocks };
