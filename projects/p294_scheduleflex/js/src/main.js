"use strict";

const fs = require("fs");
const analytics = require("./analytics");
const history = require("./history");
const mutations = require("./mutations");
const parser = require("./parser");
const query = require("./query");
const ranking = require("./ranking");
const store = require("./store");

const MAX_MINUTE = 1000000;
const MAX_CLOCK = 1440;

function handleAdd(st, tokens, out) {
  if (!parser.arity(tokens, 5)) {
    return "SYNTAX";
  }
  const tid = tokens[1];
  const title = tokens[2];
  if (!parser.isValidId(tid) || !parser.isValidTitle(title)) {
    return "ARG";
  }
  const priority = parser.parseIntStrict(tokens[3], 1, 5);
  const duration = parser.parseIntStrict(tokens[4], 1, MAX_CLOCK);
  const deadline = parser.parseIntStrict(tokens[5], 0, MAX_MINUTE);
  if (priority === null || duration === null || deadline === null) {
    return "ARG";
  }
  const err = mutations.addTask(st, tid, title, priority, duration, deadline);
  if (err.length !== 0) {
    return err;
  }
  out.push("OK ADD " + tid);
  return "";
}

function handleSched(st, tokens, out) {
  if (!parser.arity(tokens, 2)) {
    return "SYNTAX";
  }
  const tid = tokens[1];
  const start = parser.parseIntStrict(tokens[2], 0, MAX_MINUTE);
  if (!parser.isValidId(tid) || start === null) {
    return "ARG";
  }
  const err = mutations.placeTask(st, tid, start, "SCHED");
  if (err.length !== 0) {
    return err;
  }
  const task = store.findTask(st, tid);
  out.push("OK SCHED " + tid + " " + start + " " + (start + task.duration));
  const overrun = mutations.overrunMinutes(task);
  if (overrun > 0) {
    out.push("LATE " + tid + " " + overrun);
  }
  return "";
}

function handleAuto(st, tokens, out) {
  if (!parser.arity(tokens, 1)) {
    return "SYNTAX";
  }
  const tid = tokens[1];
  if (!parser.isValidId(tid)) {
    return "ARG";
  }
  const task = store.findTask(st, tid);
  if (task === null) {
    return "NOENT";
  }
  if (task.start >= 0) {
    return "STATE";
  }
  const slot = ranking.findEarliestSlot(st, task);
  if (slot < 0) {
    return "FULL";
  }
  const err = mutations.placeTask(st, tid, slot, "AUTO");
  if (err.length !== 0) {
    return err;
  }
  out.push("OK AUTO " + tid + " " + slot + " " + (slot + task.duration));
  return "";
}

function handleQuery(st, tokens, out) {
  if (!parser.arity(tokens, 2)) {
    return "SYNTAX";
  }
  const low = parser.parseIntStrict(tokens[1], 0, MAX_MINUTE);
  const high = parser.parseIntStrict(tokens[2], 0, MAX_MINUTE);
  if (low === null || high === null || low > high) {
    return "ARG";
  }
  const rows = query.rangeQuery(st, low, high);
  out.push("Q " + rows.length);
  for (const task of rows) {
    out.push("Q " + task.tid + " " + task.start + " " + (task.start + task.duration) + " " + task.priority);
  }
  return "";
}

function handleRank(st, tokens, out) {
  if (!parser.arity(tokens, 1)) {
    return "SYNTAX";
  }
  const want = parser.parseIntStrict(tokens[1], 1, 1000);
  if (want === null) {
    return "ARG";
  }
  const rows = ranking.rankPending(st, want);
  out.push("R " + rows.length);
  for (const row of rows) {
    out.push("R " + row.pos + " " + row.task.tid + " " + row.score);
  }
  return "";
}

function handleHours(st, tokens, out) {
  if (!parser.arity(tokens, 2)) {
    return "SYNTAX";
  }
  const openMin = parser.parseIntStrict(tokens[1], 0, MAX_CLOCK);
  const closeMin = parser.parseIntStrict(tokens[2], 0, MAX_CLOCK);
  if (openMin === null || closeMin === null) {
    return "ARG";
  }
  const err = mutations.setHours(st, openMin, closeMin);
  if (err.length !== 0) {
    return err;
  }
  out.push("OK HOURS " + openMin + " " + closeMin);
  return "";
}

function handleBreak(st, tokens, out) {
  if (!parser.arity(tokens, 2)) {
    return "SYNTAX";
  }
  const start = parser.parseIntStrict(tokens[1], 0, MAX_CLOCK);
  const end = parser.parseIntStrict(tokens[2], 0, MAX_CLOCK);
  if (start === null || end === null) {
    return "ARG";
  }
  const err = mutations.addBreak(st, start, end);
  if (err.length !== 0) {
    return err;
  }
  out.push("OK BREAK " + start + " " + end);
  return "";
}

function handle(st, tokens, out) {
  const cmd = tokens[0];
  if (cmd === "ADD") {
    return handleAdd(st, tokens, out);
  }
  if (cmd === "DEL") {
    if (!parser.arity(tokens, 1)) {
      return "SYNTAX";
    }
    if (!parser.isValidId(tokens[1])) {
      return "ARG";
    }
    const err = mutations.deleteTask(st, tokens[1]);
    if (err.length !== 0) {
      return err;
    }
    out.push("OK DEL " + tokens[1]);
    return "";
  }
  if (cmd === "SCHED") {
    return handleSched(st, tokens, out);
  }
  if (cmd === "AUTO") {
    return handleAuto(st, tokens, out);
  }
  if (cmd === "QUERY") {
    return handleQuery(st, tokens, out);
  }
  if (cmd === "RANK") {
    return handleRank(st, tokens, out);
  }
  if (cmd === "HOURS") {
    return handleHours(st, tokens, out);
  }
  if (cmd === "BREAK") {
    return handleBreak(st, tokens, out);
  }
  if (cmd === "STATS") {
    if (!parser.arity(tokens, 0)) {
      return "SYNTAX";
    }
    out.push(analytics.statsLine(st));
    return "";
  }
  if (cmd === "UNDO") {
    if (!parser.arity(tokens, 0)) {
      return "SYNTAX";
    }
    const undone = history.undo(st);
    if (undone.length === 0) {
      return "EMPTY";
    }
    out.push("OK UNDO " + undone);
    return "";
  }
  return "SYNTAX";
}

function run() {
  const st = store.newStore();
  const out = [];
  const input = fs.readFileSync(0, "utf8");
  const lines = input.split("\n");
  for (let i = 0; i < lines.length; i += 1) {
    const tokens = parser.tokenize(lines[i]);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0] === "QUIT" || tokens[0] === "EOF") {
      break;
    }
    const err = handle(st, tokens, out);
    if (err.length !== 0) {
      out.push("ERR " + err);
    }
  }
  if (out.length > 0) {
    process.stdout.write(out.join("\n") + "\n");
  }
  return 0;
}

if (require.main === module) {
  process.exitCode = run();
}
