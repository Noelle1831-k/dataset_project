"use strict";

const fs = require("fs");
const { tokenize, parseInteger, parseBp, parseCount, validIdent, validMetric, inValueRange, MAX_ID_LEN } = require("./parser");
const { newStore } = require("./store");
const { newHistory, undo } = require("./history");
const { applyAdd, applyUpd, applyDel } = require("./mutations");
const { describe, formatStats } = require("./analytics");
const { rankTop, scanAnomalies } = require("./ranking");
const { rangeScan, boundsOk } = require("./query");

function handleAdd(store, hist, tokens) {
  const [status, payload] = applyAdd(store, hist, tokens[1], tokens[2], tokens[3]);
  return status === "OK" ? `OK ADDED ${payload}` : payload;
}

function handleUpd(store, hist, tokens) {
  const [status, payload] = applyUpd(store, hist, tokens[1], tokens[2]);
  return status === "OK" ? `OK UPDATED ${payload}` : payload;
}

function handleDel(store, hist, tokens) {
  const [status, payload] = applyDel(store, hist, tokens[1]);
  return status === "OK" ? `OK DELETED ${payload}` : payload;
}

function handleUndo(store, hist) {
  const pid = undo(store, hist);
  return pid === null ? "ERR UNDO" : `OK UNDONE ${pid}`;
}

function handleRange(store, tokens) {
  if (!validMetric(tokens[1])) {
    return "ERR ID";
  }
  const lo = parseInteger(tokens[2]);
  const hi = parseInteger(tokens[3]);
  if (lo === null || hi === null || !inValueRange(lo) || !inValueRange(hi)) {
    return "ERR ARG";
  }
  if (!boundsOk(lo, hi)) {
    return "ERR ARG";
  }
  const rows = rangeScan(store, tokens[1], lo, hi);
  const lines = [`LIST ${rows.length}`];
  for (let i = 0; i < rows.length; i += 1) {
    lines.push(`ITEM ${rows[i].id} ${rows[i].value}`);
  }
  return lines.join("\n");
}

function handleScan(store, tokens) {
  const bp = parseBp(tokens[2]);
  const k = parseCount(tokens[3]);
  if (!validMetric(tokens[1]) || bp === null || k === null) {
    return "ERR ARG";
  }
  const result = scanAnomalies(store, tokens[1], bp, k);
  const lines = [`ANOM ${result.total}`];
  for (let i = 0; i < result.rows.length; i += 1) {
    const row = result.rows[i];
    lines.push(`ITEM ${row.id} ${row.value} ${row.dev} ${row.score}`);
  }
  return lines.join("\n");
}

function handleTop(store, tokens) {
  const k = parseCount(tokens[2]);
  if (!validMetric(tokens[1]) || k === null) {
    return "ERR ARG";
  }
  const rows = rankTop(store, tokens[1], k);
  const lines = [`TOP ${rows.length}`];
  for (let i = 0; i < rows.length; i += 1) {
    const row = rows[i];
    lines.push(`RANK ${i + 1} ${row.id} ${row.value} ${row.score}`);
  }
  return lines.join("\n");
}

function handleStats(store, tokens) {
  if (!validMetric(tokens[1])) {
    return "ERR ID";
  }
  return formatStats(describe(store, tokens[1]));
}

function dispatch(store, hist, tokens) {
  const cmd = tokens[0];
  if (cmd === "ADD") {
    return tokens.length === 4 ? handleAdd(store, hist, tokens) : "ERR SYNTAX";
  }
  if (cmd === "UPD") {
    return tokens.length === 3 ? handleUpd(store, hist, tokens) : "ERR SYNTAX";
  }
  if (cmd === "DEL") {
    return tokens.length === 2 ? handleDel(store, hist, tokens) : "ERR SYNTAX";
  }
  if (cmd === "UNDO") {
    return tokens.length === 1 ? handleUndo(store, hist) : "ERR SYNTAX";
  }
  if (cmd === "RANGE") {
    return tokens.length === 4 ? handleRange(store, tokens) : "ERR SYNTAX";
  }
  if (cmd === "SCAN") {
    return tokens.length === 4 ? handleScan(store, tokens) : "ERR SYNTAX";
  }
  if (cmd === "TOP") {
    return tokens.length === 3 ? handleTop(store, tokens) : "ERR SYNTAX";
  }
  if (cmd === "STATS") {
    return tokens.length === 2 ? handleStats(store, tokens) : "ERR SYNTAX";
  }
  return "ERR CMD";
}

function run(text) {
  const store = newStore();
  const hist = newHistory();
  const lines = text.split(/\r?\n/);
  for (let i = 0; i < lines.length; i += 1) {
    const tokens = tokenize(lines[i]);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0] === "QUIT") {
      break;
    }
    console.log(dispatch(store, hist, tokens));
  }
}

function main() {
  const text = fs.readFileSync(0, "utf8");
  run(text);
}

main();
