"use strict";

const domain = require("./domain");

function createQuery(lang, tag, low, high, sortKey, order, limit) {
  return { lang, tag, low, high, sortKey, order, limit };
}

// Short-circuit conjunction over language, tag and score range.
function matches(snippet, query) {
  if (query.lang !== null && query.lang !== undefined && snippet.lang !== query.lang) {
    return false;
  }
  if (query.tag !== null && query.tag !== undefined && snippet.tags.indexOf(query.tag) < 0) {
    return false;
  }
  if (snippet.score < query.low || snippet.score > query.high) {
    return false;
  }
  return true;
}

function compareText(left, right) {
  if (left < right) {
    return -1;
  }
  if (left > right) {
    return 1;
  }
  return 0;
}

// Primary key obeys `order`; id ties always climb ascending.
function orderRows(rows, sortKey, order) {
  const descending = order === "desc";
  rows.sort((left, right) => {
    if (sortKey === "id") {
      const delta = compareText(left.sid, right.sid);
      return descending ? -delta : delta;
    }
    const delta = sortKey === "size" ? left.size - right.size : left.score - right.score;
    if (delta !== 0) {
      return descending ? -delta : delta;
    }
    return compareText(left.sid, right.sid);
  });
  return rows;
}

function renderFilter(records, query) {
  const picked = records.filter((row) => matches(row, query));
  orderRows(picked, query.sortKey, query.order);
  const shown = picked.slice(0, query.limit);
  const lines = ["RESULT count=" + picked.length + " shown=" + shown.length];
  for (let index = 0; index < shown.length; index += 1) {
    lines.push(String(index + 1) + "|" + shown[index].stamp());
  }
  return lines;
}

function renderLeaderboard(records, top) {
  const ranked = records
    .slice()
    .sort((left, right) => {
      const delta = right.score - left.score;
      if (delta !== 0) {
        return delta;
      }
      return compareText(left.sid, right.sid);
    })
    .slice(0, top);
  const lines = ["LEADERBOARD k=" + top + " n=" + ranked.length];
  for (let index = 0; index < ranked.length; index += 1) {
    lines.push(String(index + 1) + "|" + ranked[index].rankRow());
  }
  return lines;
}

function bestScored(records) {
  let winner = null;
  for (let index = 0; index < records.length; index += 1) {
    const row = records[index];
    if (winner === null || row.score > winner.score) {
      winner = row;
    }
  }
  return winner === null ? domain.joinTags(null) : winner.sid;
}

module.exports = { createQuery, matches, compareText, orderRows, renderFilter, renderLeaderboard, bestScored };
