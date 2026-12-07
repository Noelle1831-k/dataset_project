"use strict";

const MAX_RANK = 16;

function colorCounts(canvas) {
  const counts = new Array(256).fill(0);
  for (let i = 0; i < canvas.grid.length; i += 1) {
    counts[canvas.grid[i]] += 1;
  }
  return counts;
}

function collectPairs(counts) {
  const pairs = [];
  for (let value = 0; value < 256; value += 1) {
    if (counts[value] > 0) {
      pairs.push({ value: value, count: counts[value] });
    }
  }
  return pairs;
}

function comesBefore(left, right) {
  if (left.count !== right.count) {
    return left.count > right.count;
  }
  return left.value < right.value;
}

function sortPairs(pairs) {
  for (let i = 1; i < pairs.length; i += 1) {
    const key = pairs[i];
    let j = i - 1;
    while (j >= 0 && !comesBefore(pairs[j], key)) {
      pairs[j + 1] = pairs[j];
      j -= 1;
    }
    pairs[j + 1] = key;
  }
  return pairs;
}

function topPairs(canvas, limit) {
  const pairs = sortPairs(collectPairs(colorCounts(canvas)));
  if (limit < pairs.length) {
    return pairs.slice(0, limit);
  }
  return pairs;
}

function dominantValue(canvas) {
  const pairs = topPairs(canvas, 1);
  if (pairs.length === 0) {
    return 0;
  }
  return pairs[0].value;
}

function rankReport(canvas, limit) {
  const pairs = topPairs(canvas, limit);
  const parts = ["RANK", String(pairs.length)];
  for (let i = 0; i < pairs.length; i += 1) {
    parts.push(String(pairs[i].value));
    parts.push(String(pairs[i].count));
  }
  return parts.join(" ");
}

module.exports = { MAX_RANK, colorCounts, collectPairs, comesBefore, sortPairs, topPairs, dominantValue, rankReport };
