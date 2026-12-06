"use strict";

const { leaderboardPositions } = require("./ranking");

function medianOf(values) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice().sort((a, b) => a - b);
  const mid = Math.floor(ordered.length / 2);
  if (ordered.length % 2 === 1) {
    return ordered[mid];
  }
  return Math.floor((ordered[mid - 1] + ordered[mid]) / 2);
}

function collectTags(store) {
  const tags = [];
  for (const id of store.ids()) {
    const snippet = store.get(id);
    for (const tag of snippet.tags) {
      if (tags.indexOf(tag) < 0) {
        tags.push(tag);
      }
    }
  }
  return tags;
}

function statsRows(store) {
  const total = store.count();
  let lineTotal = 0;
  let revTotal = 0;
  let scoreTotal = 0;
  let untagged = 0;
  const counts = [];
  for (const id of store.ids()) {
    const snippet = store.get(id);
    const n = snippet.lineCount();
    counts.push(n);
    lineTotal += n;
    revTotal += snippet.revs;
    scoreTotal += snippet.score();
    if (snippet.tags.length === 0) {
      untagged += 1;
    }
  }
  let mean = 0;
  if (total > 0) {
    mean = Math.floor(lineTotal / total);
  }
  const rows = [
    ["snippets", total],
    ["lines", lineTotal],
    ["mean_lines", mean],
    ["median_lines", medianOf(counts)],
    ["max_lines", counts.length > 0 ? Math.max.apply(null, counts) : 0],
    ["min_lines", counts.length > 0 ? Math.min.apply(null, counts) : 0],
    ["tags", collectTags(store).length],
    ["untagged", untagged],
    ["langs", store.distinctLangs().length],
    ["revisions", revTotal],
    ["score", scoreTotal],
  ];
  return rows;
}

function reportLines(store) {
  const out = statsRows(store).map((row) => row[0] + "|" + row[1]);
  const board = leaderboardPositions(store, "score");
  const top = [];
  for (const id of Object.keys(board).sort()) {
    if (board[id] <= 3) {
      top.push([board[id], id]);
    }
  }
  top.sort((left, right) => left[0] - right[0]);
  for (const row of top) {
    out.push("top" + row[0] + "|" + row[1]);
  }
  return out;
}

module.exports = {
  medianOf: medianOf,
  collectTags: collectTags,
  statsRows: statsRows,
  reportLines: reportLines,
};
