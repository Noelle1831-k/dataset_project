"use strict";

const parser = require("./parser");
const storeModule = require("./store");

function gradeFor(elapsed) {
  if (elapsed < 10000) {
    return "FAST";
  }
  if (elapsed < 60000) {
    return "NORMAL";
  }
  if (elapsed < 300000) {
    return "SLOW";
  }
  return "EXTREME";
}

function metrics(item) {
  const compileMs = Math.floor(item.loc * item.complexity / 50) + item.modules * 180 + 400;
  const linkMs = item.modules * 220 + Math.floor(item.loc / 100) * 30 + 150;
  const testMs = Math.floor(item.loc * item.complexity / 120) + item.modules * 70 + 200;
  const raw = compileMs + linkMs + testMs;
  const elapsed = Math.floor((raw + item.team - 1) / item.team);
  return {
    compile: compileMs,
    link: linkMs,
    test: testMs,
    raw,
    elapsed,
    grade: gradeFor(elapsed),
  };
}

function cmdEst(store, args) {
  if (args.length !== 1 || !parser.validId(args[0])) {
    return "ERR ARG";
  }
  const item = storeModule.findItem(store, args[0]);
  if (item === undefined) {
    return "ERR NOT_FOUND";
  }
  const m = metrics(item);
  return "OK EST " + item.id + " " + m.compile + " " + m.link + " " + m.test +
    " " + m.raw + " " + m.elapsed + " " + m.grade;
}

function medianOf(values) {
  const ordered = values.slice().sort((a, b) => a - b);
  const n = ordered.length;
  if (n === 0) {
    return 0;
  }
  const mid = Math.floor(n / 2);
  if (n % 2 === 1) {
    return ordered[mid];
  }
  return Math.floor((ordered[mid - 1] + ordered[mid]) / 2);
}

function cmdStats(store, args) {
  if (args.length !== 0) {
    return "ERR ARG";
  }
  const values = [];
  const buckets = { FAST: 0, NORMAL: 0, SLOW: 0, EXTREME: 0 };
  for (const item of storeModule.items(store)) {
    const m = metrics(item);
    values.push(m.elapsed);
    buckets[m.grade] += 1;
  }
  const n = values.length;
  if (n === 0) {
    return "OK STATS 0 0 0 0 0 0 0 0 0 0";
  }
  let total = 0;
  let low = values[0];
  let high = values[0];
  for (const value of values) {
    total += value;
    if (value < low) {
      low = value;
    }
    if (value > high) {
      high = value;
    }
  }
  const mean = Math.floor(total / n);
  const median = medianOf(values);
  return "OK STATS " + n + " " + total + " " + mean + " " + median + " " +
    low + " " + high + " " + buckets.FAST + " " + buckets.NORMAL + " " +
    buckets.SLOW + " " + buckets.EXTREME;
}

module.exports = { gradeFor, metrics, cmdEst, medianOf, cmdStats };
