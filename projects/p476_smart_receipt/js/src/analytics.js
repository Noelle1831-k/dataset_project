"use strict";
// Aggregate statistics and fixed-format report lines.
const { parseCategory, parseDate } = require("./parser");
const { scan } = require("./query");

function medianOf(values) {
  const n = values.length;
  if (n === 0) {
    return 0;
  }
  const mid = Math.floor(n / 2);
  if (n % 2 === 1) {
    return values[mid];
  }
  const pair = values[mid - 1] + values[mid];
  return Math.floor(pair / 2);
}

function summarize(items) {
  const values = items.map((item) => item.amount).sort((a, b) => a - b);
  const count = values.length;
  if (count === 0) {
    return [0, 0, 0, 0, 0, 0];
  }
  let total = 0;
  for (let i = 0; i < count; i += 1) {
    total += values[i];
  }
  const mean = Math.floor(total / count);
  return [count, total, mean, medianOf(values), values[0], values[count - 1]];
}

function handleStat(store, args) {
  if (args.length !== 3) {
    return ["ERR SYNTAX"];
  }
  const category = parseCategory(args[0], true);
  if (category === null) {
    return ["ERR NAME"];
  }
  const dateLo = parseDate(args[1]);
  if (dateLo === null) {
    return ["ERR DATE"];
  }
  const dateHi = parseDate(args[2]);
  if (dateHi === null) {
    return ["ERR DATE"];
  }
  if (dateLo > dateHi) {
    return ["ERR RANGE"];
  }
  const items = scan(store, category, dateLo, dateHi, 0, 100000000);
  const stats = summarize(items);
  return ["STAT " + stats.join(" ")];
}

module.exports = { medianOf, summarize, handleStat };
