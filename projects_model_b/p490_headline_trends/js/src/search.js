"use strict";

const lexer = require("./lexer");
const domain = require("./domain");

const FILTER_KEYS = ["cat", "minheat", "sent", "sentv", "order", "limit"];
const BOARD_KEYS = ["k", "cat"];
const MINHEAT_MAX = 1000000000;
const LIMIT_MAX = 200;
const K_MAX = 50;

function cmpNum(left, right) {
  if (left < right) return -1;
  if (left > right) return 1;
  return 0;
}

function cmpStr(left, right) {
  if (left < right) return -1;
  if (left > right) return 1;
  return 0;
}

function makeComparator(order) {
  if (order === "reads") {
    return (a, b) => cmpNum(b.reads, a.reads)
      || cmpNum(domain.computeHeat(b), domain.computeHeat(a))
      || cmpStr(a.hid, b.hid);
  }
  if (order === "sent") {
    return (a, b) => cmpNum(b.sent, a.sent)
      || cmpNum(b.reads, a.reads)
      || cmpStr(a.hid, b.hid);
  }
  if (order === "id") {
    return (a, b) => cmpStr(a.hid, b.hid);
  }
  return (a, b) => cmpNum(domain.computeHeat(b), domain.computeHeat(a))
    || cmpNum(b.reads, a.reads)
    || cmpStr(a.hid, b.hid);
}

function sortArticles(articles, order) {
  const sortOrder = lexer.ORDERS.indexOf(order) < 0 ? "heat" : order;
  const copy = articles.slice();
  copy.sort(makeComparator(sortOrder));
  return copy;
}

function matchesSent(value, op, target) {
  if (op === "lt") return value < target;
  if (op === "le") return value <= target;
  if (op === "eq") return value === target;
  if (op === "ne") return value !== target;
  if (op === "ge") return value >= target;
  return value > target;
}

function rejectUnknown(fields, allowed) {
  for (const key of Object.keys(fields)) {
    if (allowed.indexOf(key) < 0) return lexer.ERR_BAD_ARG;
  }
  return null;
}

function createSearchEngine(registry) {
  function filter(fields) {
    const unknown = rejectUnknown(fields, FILTER_KEYS);
    if (unknown) return { ok: false, lines: ["ERR " + unknown] };
    let cat = null;
    if (Object.prototype.hasOwnProperty.call(fields, "cat")) {
      const decoded = lexer.decodeCategory(fields.cat);
      if (decoded.error) return { ok: false, lines: ["ERR " + decoded.error] };
      cat = decoded.value;
    }
    let minheat = 0;
    if (Object.prototype.hasOwnProperty.call(fields, "minheat")) {
      const decoded = lexer.decodeBounded(fields.minheat, 0, MINHEAT_MAX);
      if (decoded.error) return { ok: false, lines: ["ERR " + decoded.error] };
      minheat = decoded.value;
    }
    let order = "heat";
    if (Object.prototype.hasOwnProperty.call(fields, "order")) {
      const decoded = lexer.decodeChoice(fields.order, lexer.ORDERS);
      if (decoded.error) return { ok: false, lines: ["ERR " + decoded.error] };
      order = decoded.value;
    }
    let limit = 0;
    if (Object.prototype.hasOwnProperty.call(fields, "limit")) {
      const decoded = lexer.decodeBounded(fields.limit, 0, LIMIT_MAX);
      if (decoded.error) return { ok: false, lines: ["ERR " + decoded.error] };
      limit = decoded.value;
    }
    let op = null;
    let target = 0;
    if (Object.prototype.hasOwnProperty.call(fields, "sent")) {
      const decoded = lexer.decodeChoice(fields.sent, lexer.SENT_OPS);
      if (decoded.error) return { ok: false, lines: ["ERR " + decoded.error] };
      op = decoded.value;
      if (!Object.prototype.hasOwnProperty.call(fields, "sentv")) {
        return { ok: false, lines: ["ERR " + lexer.ERR_SYNTAX] };
      }
      const sentv = lexer.decodeBounded(fields.sentv, -100, 100);
      if (sentv.error) return { ok: false, lines: ["ERR " + sentv.error] };
      target = sentv.value;
    } else if (Object.prototype.hasOwnProperty.call(fields, "sentv")) {
      return { ok: false, lines: ["ERR " + lexer.ERR_SYNTAX] };
    }
    const rows = [];
    for (const article of registry.all()) {
      if (cat !== null && article.cat !== cat) continue;
      if (domain.computeHeat(article) < minheat) continue;
      if (op !== null && !matchesSent(article.sent, op, target)) continue;
      rows.push(article);
    }
    let ordered = sortArticles(rows, order);
    if (limit > 0 && ordered.length > limit) ordered = ordered.slice(0, limit);
    const lines = ["MARK " + String(ordered.length)];
    for (const article of ordered) lines.push("ROW " + domain.formatRow(article));
    return { ok: true, lines };
  }

  function leaderboard(fields) {
    const unknown = rejectUnknown(fields, BOARD_KEYS);
    if (unknown) return { ok: false, lines: ["ERR " + unknown] };
    let k = 10;
    if (Object.prototype.hasOwnProperty.call(fields, "k")) {
      const decoded = lexer.decodeBounded(fields.k, 1, K_MAX);
      if (decoded.error) return { ok: false, lines: ["ERR " + decoded.error] };
      k = decoded.value;
    }
    let cat = null;
    if (Object.prototype.hasOwnProperty.call(fields, "cat")) {
      const decoded = lexer.decodeCategory(fields.cat);
      if (decoded.error) return { ok: false, lines: ["ERR " + decoded.error] };
      cat = decoded.value;
    }
    const pool = registry.byCategory(cat);
    let ranked = sortArticles(pool, "heat");
    if (ranked.length > k) ranked = ranked.slice(0, k);
    const lines = ["BOARD " + String(ranked.length)];
    for (let i = 0; i < ranked.length; i += 1) {
      const article = ranked[i];
      lines.push("TOP " + String(i + 1) + " " + article.hid + " "
        + String(domain.computeHeat(article)) + " " + String(article.reads));
    }
    return { ok: true, lines };
  }

  return { filter, leaderboard };
}

module.exports = { createSearchEngine, sortArticles, makeComparator };
