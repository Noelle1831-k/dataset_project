"use strict";

const lexer = require("./lexer");
const metrics = require("./metrics");
const domain = require("./domain");

const FILTER_FIELDS = ["players", "difficulty", "resources", "missions", "targets", "score"];
const PREDICATES = ["lt", "lte", "gt", "gte", "eq"];
const SORT_FIELDS = ["id", "players", "difficulty", "resources", "missions", "targets", "score"];

function fail(code) {
  return ["ERR " + code];
}

function fieldValue(challenge, field) {
  if (field === "score") {
    return metrics.scoreOf(challenge);
  }
  if (field === "missions") {
    return domain.missionCount(challenge);
  }
  if (field === "targets") {
    return domain.missionTargets(challenge);
  }
  if (field === "players") {
    return challenge.players;
  }
  if (field === "difficulty") {
    return challenge.difficulty;
  }
  if (field === "resources") {
    return challenge.resources;
  }
  return 0;
}

function passes(actual, op, expected) {
  if (op === "lt") {
    return actual < expected;
  }
  if (op === "lte") {
    return actual <= expected;
  }
  if (op === "gt") {
    return actual > expected;
  }
  if (op === "gte") {
    return actual >= expected;
  }
  return actual === expected;
}

function compareRows(a, b, field) {
  if (field === "id") {
    return a.cid < b.cid ? -1 : (a.cid > b.cid ? 1 : 0);
  }
  const left = fieldValue(a, field);
  const right = fieldValue(b, field);
  if (left !== right) {
    return right - left;
  }
  return a.cid < b.cid ? -1 : (a.cid > b.cid ? 1 : 0);
}

function filterCommand(registry, pairs) {
  const allowed = ["field", "op", "value", "board", "sort", "limit"];
  if (!lexer.noExtraKeys(pairs, allowed)) {
    return fail("ARG");
  }
  if (pairs.field === undefined || pairs.op === undefined || pairs.value === undefined) {
    return fail("ARG");
  }
  const field = lexer.wordField(pairs, "field", FILTER_FIELDS);
  if (field.code) {
    return fail(field.code);
  }
  const op = lexer.wordField(pairs, "op", PREDICATES);
  if (op.code) {
    return fail(op.code);
  }
  const wanted = lexer.intField(pairs, "value", -100000, 100000);
  if (wanted.code) {
    return fail(wanted.code);
  }
  const board = lexer.wordField(pairs, "board", domain.BOARDS, false);
  if (board.code) {
    return fail(board.code);
  }
  const order = lexer.wordField(pairs, "sort", SORT_FIELDS, false);
  if (order.code) {
    return fail(order.code);
  }
  const limit = lexer.intField(pairs, "limit", 1, 50, false);
  if (limit.code) {
    return fail(limit.code);
  }
  const rows = [];
  for (const challenge of registry.all()) {
    if (board.value !== null && challenge.board !== board.value) {
      continue;
    }
    if (passes(fieldValue(challenge, field.value), op.value, wanted.value)) {
      rows.push(challenge);
    }
  }
  const sortField = order.value === null ? "score" : order.value;
  rows.sort((a, b) => compareRows(a, b, sortField));
  const taken = rows.slice(0, limit.value === null ? 10 : limit.value);
  const lines = ["OK FILTER count=" + taken.length];
  for (const challenge of taken) {
    lines.push(metrics.renderRow(challenge, metrics.scoreOf(challenge)));
  }
  return lines;
}

function leaderboardCommand(registry, pairs) {
  const allowed = ["k", "board"];
  if (!lexer.noExtraKeys(pairs, allowed)) {
    return fail("ARG");
  }
  const k = lexer.intField(pairs, "k", 1, 10);
  if (k.code) {
    return fail(k.code);
  }
  const board = lexer.wordField(pairs, "board", domain.BOARDS, false);
  if (board.code) {
    return fail(board.code);
  }
  const eligible = [];
  for (const challenge of registry.all()) {
    if (board.value !== null && challenge.board !== board.value) {
      continue;
    }
    eligible.push(challenge);
  }
  eligible.sort((a, b) => {
    const scoreDiff = metrics.scoreOf(b) - metrics.scoreOf(a);
    if (scoreDiff !== 0) {
      return scoreDiff;
    }
    const missionDiff = domain.missionCount(b) - domain.missionCount(a);
    if (missionDiff !== 0) {
      return missionDiff;
    }
    const targetDiff = domain.missionTargets(b) - domain.missionTargets(a);
    if (targetDiff !== 0) {
      return targetDiff;
    }
    return a.cid < b.cid ? -1 : (a.cid > b.cid ? 1 : 0);
  });
  const taken = eligible.slice(0, k.value);
  const scores = [];
  const lines = ["OK LEADERBOARD count=" + taken.length];
  let rank = 0;
  for (const challenge of taken) {
    rank += 1;
    const value = metrics.scoreOf(challenge);
    scores.push(value);
    lines.push("RANK " + rank + " id=" + challenge.cid + " score=" + value +
      " tier=" + metrics.tierOf(value));
  }
  lines.push(metrics.renderSummary(scores));
  return lines;
}

module.exports = { filterCommand, leaderboardCommand, fieldValue, passes };
