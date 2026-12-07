"use strict";

const store = require("./store");

const NEAR_BP = 7000;

function lcsLength(left, right) {
  const rows = left.length + 1;
  const cols = right.length + 1;
  const table = Array.from({ length: rows }, () => new Array(cols).fill(0));
  for (let i = 1; i < rows; i += 1) {
    for (let j = 1; j < cols; j += 1) {
      if (left[i - 1] === right[j - 1]) {
        table[i][j] = table[i - 1][j - 1] + 1;
      } else if (table[i - 1][j] >= table[i][j - 1]) {
        table[i][j] = table[i - 1][j];
      } else {
        table[i][j] = table[i][j - 1];
      }
    }
  }
  return table[rows - 1][cols - 1];
}

function similarity(left, right) {
  const lcs = lcsLength(left, right);
  const longest = Math.max(left.length, right.length);
  const score = Math.floor((10000 * lcs) / longest);
  return { score, lcs, longest };
}

function findPairs(state, threshold, limit) {
  const blocks = store.blocksById(state);
  const pairs = [];
  for (let i = 0; i < blocks.length; i += 1) {
    for (let j = i + 1; j < blocks.length; j += 1) {
      const sim = similarity(blocks[i].tokens, blocks[j].tokens);
      if (sim.score >= threshold) {
        pairs.push({
          first: blocks[i].id,
          second: blocks[j].id,
          score: sim.score,
          lcs: sim.lcs,
          longest: sim.longest,
        });
      }
    }
  }
  pairs.sort((left, right) => {
    if (left.score !== right.score) {
      return right.score - left.score;
    }
    if (left.first !== right.first) {
      return left.first - right.first;
    }
    return left.second - right.second;
  });
  const shown = pairs.slice(0, limit);
  for (const pair of shown) {
    console.log(`PAIR ${pair.first} ${pair.second} ${pair.score} ${pair.lcs} ${pair.longest}`);
  }
  console.log(`END ${shown.length}`);
}

module.exports = { NEAR_BP, lcsLength, similarity, findPairs };
