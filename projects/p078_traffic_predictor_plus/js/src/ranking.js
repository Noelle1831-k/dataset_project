"use strict";

const query = require("./query");

function compareRows(left, right) {
  if (left.score !== right.score) {
    return right.score - left.score;
  }
  if (left.sid < right.sid) {
    return -1;
  }
  if (left.sid > right.sid) {
    return 1;
  }
  return 0;
}

function scoreRows(s, hour) {
  const rows = [];
  for (const segment of s.allSegments()) {
    rows.push({ score: query.predictScore(segment, hour), sid: segment.sid });
  }
  rows.sort(compareRows);
  return rows;
}

function topK(s, k, hour) {
  const rows = scoreRows(s, hour);
  let limit = rows.length;
  if (k < limit) {
    limit = k;
  }
  const selected = [];
  let index = 0;
  while (index < limit) {
    selected.push(rows[index]);
    index += 1;
  }
  return selected;
}

function formatRank(s, k, hour) {
  const rows = topK(s, k, hour);
  if (rows.length === 0) {
    return ["RANK EMPTY"];
  }
  const lines = [];
  let position = 1;
  for (const row of rows) {
    lines.push("RANK " + position + " " + row.sid + " " + row.score);
    position += 1;
  }
  return lines;
}

module.exports = { scoreRows, topK, formatRank };
