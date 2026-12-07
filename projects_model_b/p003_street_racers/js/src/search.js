"use strict";

const { CLASSES } = require("./domain");
const { parseInteger, decodeChoice, rejectExtra } = require("./lexer");

function decodeStandings(args) {
  const allowed = ["class", "sort", "limit", "min"];
  if (rejectExtra(args, allowed)) return null;
  const klass = decodeChoice(args.class, ["all"].concat(CLASSES), "all");
  const order = decodeChoice(args.sort, ["total", "best", "runs", "id"], "total");
  const limit = Object.prototype.hasOwnProperty.call(args, "limit")
    ? parseInteger(args.limit, 1, 20) : 5;
  const minimum = Object.prototype.hasOwnProperty.call(args, "min")
    ? parseInteger(args.min, 0, 10000) : 0;
  if (klass === null || order === null || limit === null || minimum === null) return null;
  return { klass, order, limit, minimum };
}

function selectRacers(registry, klass, minimum) {
  const selected = [];
  for (const racer of registry.all()) {
    if (klass !== "all" && racer.klass !== klass) continue;
    if (racer.total < minimum) continue;
    selected.push(racer);
  }
  return selected;
}

function compareBy(order, left, right) {
  if (order === "best") {
    return (right.best - left.best) || (right.total - left.total) || (right.runs - left.runs)
      || (left.rid < right.rid ? -1 : left.rid > right.rid ? 1 : 0);
  }
  if (order === "runs") {
    return (right.runs - left.runs) || (right.total - left.total) || (right.best - left.best)
      || (left.rid < right.rid ? -1 : left.rid > right.rid ? 1 : 0);
  }
  if (order === "id") {
    return (left.rid < right.rid ? -1 : left.rid > right.rid ? 1 : 0)
      || (right.total - left.total);
  }
  return (right.total - left.total) || (right.best - left.best) || (right.runs - left.runs)
    || (left.rid < right.rid ? -1 : left.rid > right.rid ? 1 : 0);
}

function rankRacers(racers, order) {
  return racers.slice().sort((a, b) => compareBy(order, a, b));
}

function standings(registry, args) {
  const plan = decodeStandings(args);
  if (plan === null) return ["ERR ARG"];
  const pool = selectRacers(registry, plan.klass, plan.minimum);
  if (pool.length === 0) return ["ERR EMPTY"];
  const ranked = rankRacers(pool, plan.order).slice(0, plan.limit);
  const lines = ["OK STANDINGS count=" + ranked.length];
  ranked.forEach((racer, index) => {
    lines.push("RANK pos=" + (index + 1) + " id=" + racer.rid + " class=" + racer.klass
      + " total=" + racer.total + " best=" + racer.best + " runs=" + racer.runs);
  });
  return lines;
}

module.exports = { decodeStandings, selectRacers, rankRacers, standings };
