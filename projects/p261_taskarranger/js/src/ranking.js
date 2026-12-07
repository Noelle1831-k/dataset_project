"use strict";

const parser = require("./parser");

const TOP_LIMIT = 999;

function compareRank(a, b) {
  if (a.priority !== b.priority) {
    return b.priority - a.priority;
  }
  if (a.duration !== b.duration) {
    return a.duration - b.duration;
  }
  if (a.taskId < b.taskId) {
    return -1;
  }
  if (a.taskId > b.taskId) {
    return 1;
  }
  return 0;
}

function rankTasks(store, limit) {
  const ordered = store.ordered().slice();
  ordered.sort(compareRank);
  if (ordered.length > limit) {
    return ordered.slice(0, limit);
  }
  return ordered;
}

function parseTopK(args) {
  if (args.length !== 1) {
    return { limit: 0, error: "ARGS" };
  }
  const limit = parser.parseInteger(args[0]);
  if (limit === null || limit < 1 || limit > TOP_LIMIT) {
    return { limit: 0, error: "K" };
  }
  return { limit, error: null };
}

function renderTop(store, args) {
  const parsed = parseTopK(args);
  if (parsed.error !== null) {
    return ["ERR " + parsed.error];
  }
  const hits = rankTasks(store, parsed.limit);
  const lines = ["TOP " + hits.length];
  for (let i = 0; i < hits.length; i += 1) {
    lines.push(hits[i].render());
  }
  return lines;
}

module.exports = { TOP_LIMIT, compareRank, rankTasks, parseTopK, renderTop };
