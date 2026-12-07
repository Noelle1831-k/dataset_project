"use strict";

const { readInt, readChoice, validId } = require("./lexer");

const SORT_KEYS = ["id", "adherence", "load", "weekly"];

function stateOf(user) {
  if (!user.plan) return "NONE";
  return user.plan.revision === user.revision ? "ACTIVE" : "STALE";
}

function metricValue(user, key) {
  if (key === "adherence") return user.adherence;
  if (!user.plan) return 0;
  if (key === "load") return user.plan.totalLoad;
  return user.plan.weeklyMinutes;
}

function compareId(a, b) {
  if (a.userId < b.userId) return -1;
  if (a.userId > b.userId) return 1;
  return 0;
}

function filterUsers(repo, args) {
  const allowed = new Set(["level", "goal", "days", "equipment", "min_adherence",
    "sort", "order", "limit"]);
  for (const key of Object.keys(args)) {
    if (!allowed.has(key)) return ["ERR FIELD"];
  }
  const filters = {};
  const checks = [["level", 1, 5], ["days", 2, 7], ["min_adherence", 0, 100], ["limit", 1, 20]];
  for (const [key, low, high] of checks) {
    if (args[key] !== undefined) {
      const decoded = readInt(args[key], low, high);
      if (decoded.code) return ["ERR " + decoded.code];
      filters[key] = decoded.value;
    }
  }
  if (args.goal !== undefined) {
    const decoded = readChoice(args.goal, ["strength", "endurance", "weight_loss", "mobility"]);
    if (decoded.code) return ["ERR " + decoded.code];
    filters.goal = decoded.value;
  }
  if (args.equipment !== undefined) {
    const decoded = readChoice(args.equipment, ["bodyweight", "basic", "gym"]);
    if (decoded.code) return ["ERR " + decoded.code];
    filters.equipment = decoded.value;
  }
  const sortKey = readChoice(args.sort === undefined ? "id" : args.sort, SORT_KEYS);
  if (sortKey.code) return ["ERR " + sortKey.code];
  const order = readChoice(args.order === undefined ? "asc" : args.order, ["asc", "desc"]);
  if (order.code) return ["ERR " + order.code];
  const limit = filters.limit === undefined ? 20 : filters.limit;

  const matched = [];
  for (const user of repo.values()) {
    if (filters.level !== undefined && user.level !== filters.level) continue;
    if (filters.goal !== undefined && user.goal !== filters.goal) continue;
    if (filters.days !== undefined && user.days !== filters.days) continue;
    if (filters.equipment !== undefined && user.equipment !== filters.equipment) continue;
    if (filters.min_adherence !== undefined && user.adherence < filters.min_adherence) continue;
    matched.push(user);
  }
  matched.sort(compareId);
  if (sortKey.value !== "id") {
    matched.sort((a, b) => {
      const av = metricValue(a, sortKey.value);
      const bv = metricValue(b, sortKey.value);
      return order.value === "desc" ? bv - av : av - bv;
    });
  } else if (order.value === "desc") {
    matched.sort((a, b) => compareId(b, a));
  }
  const shown = matched.slice(0, limit);
  const lines = ["OK FILTER count=" + matched.length];
  for (const user of shown) {
    const planId = user.plan ? user.plan.planId : "none";
    lines.push("FILTER id=" + user.userId + " level=" + user.level + " goal=" + user.goal +
      " days=" + user.days + " minutes=" + user.minutes + " equipment=" + user.equipment +
      " adherence=" + user.adherence + " plan=" + planId + " state=" + stateOf(user));
  }
  return lines;
}

function leaderboard(repo, args) {
  const allowed = new Set(["metric", "top"]);
  for (const key of Object.keys(args)) {
    if (!allowed.has(key)) return ["ERR FIELD"];
  }
  if (args.metric === undefined || args.top === undefined) return ["ERR VALUE"];
  const metric = readChoice(args.metric, ["adherence", "load", "weekly"]);
  if (metric.code) return ["ERR " + metric.code];
  const top = readInt(args.top, 1, 20);
  if (top.code) return ["ERR " + top.code];
  const ranked = repo.values().sort((a, b) => {
    const delta = metricValue(b, metric.value) - metricValue(a, metric.value);
    return delta !== 0 ? delta : compareId(a, b);
  });
  const count = Math.min(top.value, ranked.length);
  const lines = ["OK LEADERBOARD metric=" + metric.value + " count=" + count];
  ranked.slice(0, top.value).forEach((user, index) => {
    lines.push("RANK " + (index + 1) + " id=" + user.userId + " value=" +
      metricValue(user, metric.value));
  });
  return lines;
}

module.exports = { filterUsers, leaderboard, stateOf, metricValue };
