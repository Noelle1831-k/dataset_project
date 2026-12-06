const { TOP_K_MAX, classifyInt } = require("./parser");
const { allItems } = require("./store");

function trendOf(item) {
  const score = item.score * 4;
  const mood = item.sent * 25;
  const reach = item.views * 7;
  return score + mood + reach;
}

function compareTrend(left, right) {
  const lt = trendOf(left);
  const rt = trendOf(right);
  if (lt > rt) {
    return -1;
  }
  if (lt < rt) {
    return 1;
  }
  if (left.score > right.score) {
    return -1;
  }
  if (left.score < right.score) {
    return 1;
  }
  if (left.id < right.id) {
    return -1;
  }
  if (left.id > right.id) {
    return 1;
  }
  return 0;
}

function rankRows(store) {
  const rows = allItems(store);
  rows.sort(compareTrend);
  return rows;
}

function topRows(store, k) {
  const ordered = rankRows(store);
  let cut = k;
  if (cut > ordered.length) {
    cut = ordered.length;
  }
  const head = [];
  let idx = 0;
  while (idx < cut) {
    head.push(ordered[idx]);
    idx += 1;
  }
  return head;
}

function parseTopk(tok) {
  const check = classifyInt(tok, 1, TOP_K_MAX);
  if (check.code === "bad") {
    return { code: "bad", value: 0 };
  }
  if (check.code === "range") {
    return { code: "range", value: 0 };
  }
  return { code: "ok", value: check.value };
}

module.exports = { trendOf, compareTrend, rankRows, topRows, parseTopk };
