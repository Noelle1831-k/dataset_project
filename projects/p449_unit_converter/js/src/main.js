"use strict";

const fs = require("fs");
const analytics = require("./analytics");
const historyModule = require("./history");
const mutations = require("./mutations");
const parser = require("./parser");
const query = require("./query");
const storeModule = require("./store");

function parseCount(tok, limit) {
  const value = parser.parseSignedInt(tok);
  if (value === null) {
    return null;
  }
  if (value < 0) {
    return null;
  }
  if (value > limit) {
    return null;
  }
  return value;
}

function handleDefine(st, hist, toks) {
  if (toks.length !== 5) {
    return "ERR ARG";
  }
  const name = parser.parseName(toks[1]);
  const dim = parser.parseDim(toks[2]);
  if (name === null || dim === null) {
    return "ERR ARG";
  }
  const factor = parser.parseSignedInt(toks[3]);
  const offset = parser.parseSignedInt(toks[4]);
  const reply = mutations.defineUnit(st, name, dim, factor, offset);
  if (reply.startsWith("OK ")) {
    const rec = st.get(name);
    if (rec !== null) {
      hist.recordDefine(rec);
    }
  }
  return reply;
}

function handleRemove(st, hist, toks) {
  if (toks.length !== 2) {
    return "ERR ARG";
  }
  const name = parser.parseName(toks[1]);
  if (name === null) {
    return "ERR ARG";
  }
  if (!st.exists(name)) {
    return "ERR UNKNOWN_UNIT";
  }
  if (st.isBuiltin(name)) {
    return "ERR BUILTIN";
  }
  const rec = st.get(name);
  const reply = mutations.removeUnit(st, name);
  if (rec !== null) {
    hist.recordRemove(rec);
  }
  return reply;
}

function handleConvert(st, hist, toks) {
  if (toks.length !== 4) {
    return "ERR ARG";
  }
  const value = parser.parseSignedInt(toks[1]);
  const src = parser.parseName(toks[2]);
  const dst = parser.parseName(toks[3]);
  if (value === null || src === null || dst === null) {
    return "ERR ARG";
  }
  const step = mutations.convertValue(st, value, src, dst);
  if (step.err !== null) {
    return step.err;
  }
  hist.recordConv(src, dst, value, step.out);
  return "OK " + String(step.out);
}

function handleBatch(st, hist, toks) {
  if (toks.length < 3) {
    return "ERR ARG";
  }
  const src = parser.parseName(toks[1]);
  const dst = parser.parseName(toks[2]);
  if (src === null || dst === null) {
    return "ERR ARG";
  }
  const values = [];
  for (let i = 3; i < toks.length; i += 1) {
    const value = parser.parseSignedInt(toks[i]);
    if (value === null) {
      return "ERR ARG";
    }
    values.push(value);
  }
  if (values.length > parser.BATCH_MAX) {
    return "ERR TOO_MANY";
  }
  const result = mutations.batchValues(st, src, dst, values);
  if (result.err !== null) {
    return result.err;
  }
  const parts = ["OK", String(result.results.length)];
  for (const out of result.results) {
    parts.push(String(out));
  }
  for (let i = 0; i < values.length; i += 1) {
    hist.recordConv(src, dst, values[i], result.results[i]);
  }
  return parts.join(" ");
}

function handleHistory(hist, toks) {
  if (toks.length !== 2) {
    return "ERR ARG";
  }
  const count = parseCount(toks[1], 1000);
  if (count === null) {
    return "ERR ARG";
  }
  const rows = hist.recent(count);
  const parts = ["OK", String(rows.length)];
  for (const row of rows) {
    parts.push(row.src + ":" + row.dst + ":" + String(row.value) + "->" + String(row.out));
  }
  return parts.join(" ");
}

function handleUndo(st, hist, toks) {
  if (toks.length !== 2) {
    return "ERR ARG";
  }
  const count = parseCount(toks[1], 1000);
  if (count === null) {
    return "ERR ARG";
  }
  const done = hist.undo(st, count);
  return "OK " + String(done);
}

function handleList(st, toks) {
  if (toks.length === 1) {
    return query.listUnits(st, null);
  }
  if (toks.length !== 2) {
    return "ERR ARG";
  }
  const dim = parser.parseDim(toks[1]);
  if (dim === null) {
    return "ERR QUERY";
  }
  return query.listUnits(st, dim);
}

function handleScan(st, toks) {
  if (toks.length !== 4) {
    return "ERR ARG";
  }
  const dim = parser.parseDim(toks[1]);
  const low = parser.parseSignedInt(toks[2]);
  const high = parser.parseSignedInt(toks[3]);
  if (dim === null || low === null || high === null) {
    return "ERR QUERY";
  }
  if (low < 0 || high < low) {
    return "ERR RANGE";
  }
  const hits = query.countMatches(st, dim, low, high);
  const rows = query.scanFactor(st, dim, low, high);
  const parts = ["OK", String(hits)];
  for (const rec of rows) {
    parts.push(rec.name + ":" + String(rec.factor));
  }
  return parts.join(" ");
}

function handleStats(st, hist, toks) {
  if (toks.length === 1) {
    return analytics.formatStats(st, hist);
  }
  if (toks.length === 2 && toks[1] === "dims") {
    return analytics.formatDimReport(st);
  }
  return "ERR ARG";
}

function dispatch(st, hist, line) {
  const toks = parser.splitLine(line);
  if (toks.length === 0) {
    return null;
  }
  const cmd = toks[0];
  if (cmd === "QUIT") {
    return "QUIT";
  }
  if (cmd === "DEFINE") {
    return handleDefine(st, hist, toks);
  }
  if (cmd === "REMOVE") {
    return handleRemove(st, hist, toks);
  }
  if (cmd === "CONVERT") {
    return handleConvert(st, hist, toks);
  }
  if (cmd === "BATCH") {
    return handleBatch(st, hist, toks);
  }
  if (cmd === "HISTORY") {
    return handleHistory(hist, toks);
  }
  if (cmd === "UNDO") {
    return handleUndo(st, hist, toks);
  }
  if (cmd === "LIST") {
    return handleList(st, toks);
  }
  if (cmd === "SCAN") {
    return handleScan(st, toks);
  }
  if (cmd === "STATS") {
    return handleStats(st, hist, toks);
  }
  return "ERR SYNTAX";
}

function main() {
  const st = new storeModule.Store();
  const hist = new historyModule.History();
  const data = fs.readFileSync(0, "utf8");
  const lines = data.split("\n");
  for (const line of lines) {
    let reply = null;
    try {
      reply = dispatch(st, hist, line);
    } catch (err) {
      reply = "ERR INTERNAL";
    }
    if (reply === null) {
      continue;
    }
    if (reply === "QUIT") {
      return 0;
    }
    console.log(reply);
  }
  return 0;
}

process.exit(main());
