"use strict";

const fs = require("fs");
const parser = require("./parser");
const store = require("./store");
const mutations = require("./mutations");
const history = require("./history");
const query = require("./query");
const ranking = require("./ranking");
const analytics = require("./analytics");

function fields(tail, count) {
  const toks = [];
  let rest = tail;
  let step = 0;
  while (step < count) {
    const picked = parser.takeToken(rest);
    toks.push(picked[0]);
    rest = picked[1];
    step += 1;
  }
  if (rest.trim() !== "") {
    return null;
  }
  return toks;
}

function handleDefine(e, line) {
  const args = parser.splitArgs(line);
  const sid = args[1];
  if (sid === "") {
    return ["ERR SYNTAX"];
  }
  const f = fields(args[2], 3);
  if (f === null) {
    return ["ERR SYNTAX"];
  }
  const indentInfo = parser.parseIntStrict(f[0]);
  const widthInfo = parser.parseIntStrict(f[1]);
  if (!indentInfo[0] || !widthInfo[0]) {
    return ["ERR SYNTAX"];
  }
  const res = store.defineStyle(e, sid, indentInfo[1], widthInfo[1], f[2]);
  if (!res[0]) {
    return ["ERR " + res[1]];
  }
  return ["OK DEFINE " + sid + " " + indentInfo[1] + " " + widthInfo[1] + " " + f[2]];
}

function handleLoad(e, line) {
  const args = parser.splitArgs(line);
  const bid = args[1];
  if (bid === "") {
    return ["ERR SYNTAX"];
  }
  const f = fields(args[2], 2);
  if (f === null) {
    return ["ERR SYNTAX"];
  }
  const res = store.loadBuffer(e, bid, f[0], f[1]);
  if (!res[0]) {
    return ["ERR " + res[1]];
  }
  return ["OK LOAD " + bid + " " + f[0] + " " + f[1]];
}

function handleAppend(e, line) {
  const args = parser.splitArgs(line);
  const bid = args[1];
  if (bid === "") {
    return ["ERR SYNTAX"];
  }
  const res = mutations.appendLine(e, bid, args[2]);
  if (!res[0]) {
    return ["ERR " + res[1]];
  }
  return ["OK APPEND " + bid + " " + res[2]];
}

function handleFormat(e, line) {
  const args = parser.splitArgs(line);
  if (args[2].trim() !== "") {
    return ["ERR SYNTAX"];
  }
  const res = mutations.formatBuffer(e, args[1]);
  if (!res[0]) {
    return ["ERR " + res[1]];
  }
  return ["OK FORMAT " + args[1] + " " + res[2] + " " + res[3]];
}

function handleCheck(e, line) {
  const args = parser.splitArgs(line);
  if (args[2].trim() !== "") {
    return ["ERR SYNTAX"];
  }
  const b = store.getBuffer(e, args[1]);
  if (b === undefined) {
    return ["ERR NO_BUF"];
  }
  const style = store.styleOf(e, b);
  if (style === undefined) {
    return ["ERR NO_STYLE"];
  }
  const found = analytics.issues(b, style);
  const out = ["CHECK " + args[1] + " " + found.length];
  for (const entry of found) {
    out.push("ISSUE " + entry[0] + " " + entry[1]);
  }
  return out;
}

function handleUndo(e, line) {
  const args = parser.splitArgs(line);
  const bid = args[1];
  if (bid === "") {
    return ["ERR SYNTAX"];
  }
  let n = 1;
  if (args[2].trim() !== "") {
    const f = fields(args[2], 1);
    if (f === null) {
      return ["ERR SYNTAX"];
    }
    const parsed = parser.parseIntStrict(f[0]);
    if (!parsed[0]) {
      return ["ERR SYNTAX"];
    }
    n = parsed[1];
  }
  const res = history.undo(e, bid, n);
  if (!res[0]) {
    return ["ERR " + res[1]];
  }
  return ["OK UNDO " + bid + " " + res[2] + " " + res[3]];
}

function handleList(e, line) {
  const args = parser.splitArgs(line);
  if (args[1] === "") {
    return ["ERR SYNTAX"];
  }
  const f = fields(args[2], 2);
  if (f === null) {
    return ["ERR SYNTAX"];
  }
  const parsed = parser.parseIntStrict(f[1]);
  if (!parsed[0] || parsed[1] < 1 || parsed[1] > 1000) {
    return ["ERR RANGE"];
  }
  if (!query.validFilter(args[1])) {
    return ["ERR BAD_LANG"];
  }
  if (!ranking.validKey(f[0])) {
    return ["ERR BAD_KEY"];
  }
  const rows = analytics.buildRows(e, query.selectLang(e, args[1]));
  const picked = ranking.top(rows, f[0], parsed[1]);
  const out = ["LIST " + picked.length];
  for (const r of picked) {
    out.push("BUF " + r.buf.bid + " " + r.buf.lang + " " + r.buf.sid + " " + r.lines + " " + r.chars + " " + r.issues);
  }
  return out;
}

function handleStats(e, line) {
  const head = parser.splitHead(line);
  if (head[1] !== "") {
    return ["ERR SYNTAX"];
  }
  const values = analytics.stats(e);
  return ["STATS " + values.join(" ")];
}

function handle(e, line) {
  const head = parser.splitHead(line);
  const cmd = head[0].toUpperCase();
  if (cmd === "DEFINE") {
    return handleDefine(e, line);
  }
  if (cmd === "LOAD") {
    return handleLoad(e, line);
  }
  if (cmd === "APPEND") {
    return handleAppend(e, line);
  }
  if (cmd === "FORMAT") {
    return handleFormat(e, line);
  }
  if (cmd === "CHECK") {
    return handleCheck(e, line);
  }
  if (cmd === "UNDO") {
    return handleUndo(e, line);
  }
  if (cmd === "LIST") {
    return handleList(e, line);
  }
  if (cmd === "STATS") {
    return handleStats(e, line);
  }
  return ["ERR UNKNOWN_CMD"];
}

function run() {
  const engine = new store.Engine();
  const data = fs.readFileSync(0, "utf8");
  const rows = data.split("\n");
  for (let idx = 0; idx < rows.length; idx += 1) {
    const line = rows[idx].replace(/\r$/, "");
    if (line.trim() === "") {
      continue;
    }
    if (line.trim() === "QUIT") {
      break;
    }
    const out = handle(engine, line);
    if (out.length > 0) {
      process.stdout.write(out.join("\n") + "\n");
    }
  }
  return 0;
}

process.exitCode = run();
