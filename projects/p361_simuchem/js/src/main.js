"use strict";

const fs = require("fs");
const {
  tokenize,
  isSpaceLine,
  parseIntStrict,
  parseBounded,
  validId,
  parseKey
} = require("./parser");
const { Store } = require("./store");
const { registerSpecies, simulateRun } = require("./mutations");
const { History } = require("./history");
const { filterQuery, findRun } = require("./query");
const { topK } = require("./ranking");
const { summarize, formatStats, formatRun } = require("./analytics");

const OUT = [];

function emit(text) {
  OUT.push(text);
}

function handleSpecies(store, history, toks) {
  if (toks.length !== 6) {
    emit("ERR BADARG");
    return;
  }
  const sid = toks[1];
  if (!validId(sid)) {
    emit("ERR BADARG");
    return;
  }
  const atoms = parseBounded(toks[2], 1, 999);
  const bond = parseBounded(toks[3], 0, 100000);
  const entropy = parseBounded(toks[4], 0, 10000);
  const barrier = parseBounded(toks[5], 0, 100000);
  if (atoms === null || bond === null || entropy === null || barrier === null) {
    emit("ERR BADARG");
    return;
  }
  if (!store.canAddSpecies(sid)) {
    emit("ERR LIMIT");
    return;
  }
  const previous = registerSpecies(store, sid, atoms, bond, entropy, barrier);
  history.recordSpecies(sid, previous);
  emit("OK SPECIES " + sid);
}

function handleRun(store, history, toks) {
  if (toks.length !== 6) {
    emit("ERR BADARG");
    return;
  }
  const rid = toks[1];
  const cid = toks[2];
  if (!validId(rid) || !validId(cid)) {
    emit("ERR BADARG");
    return;
  }
  const temp = parseBounded(toks[3], 0, 2000);
  const pressure = parseBounded(toks[4], 1, 10000);
  const factor = parseBounded(toks[5], 0, 1000);
  if (temp === null || pressure === null || factor === null) {
    emit("ERR BADARG");
    return;
  }
  const result = simulateRun(store, rid, cid, temp, pressure, factor);
  if (result === "NOENT" || result === "LIMIT") {
    emit("ERR " + result);
    return;
  }
  history.recordRun(result);
  emit("OK RUN " + result.runId);
}

function handleUndo(store, history, toks) {
  if (toks.length !== 1) {
    emit("ERR BADARG");
    return;
  }
  if (history.depth() === 0) {
    emit("ERR EMPTY");
    return;
  }
  const kind = history.undo(store);
  if (kind === null) {
    emit("ERR EMPTY");
    return;
  }
  emit("OK UNDO " + kind);
}

function handleShow(store, toks) {
  if (toks.length !== 2) {
    emit("ERR BADARG");
    return;
  }
  const runId = parseIntStrict(toks[1]);
  if (runId === null) {
    emit("ERR BADARG");
    return;
  }
  const rec = findRun(store, runId);
  if (rec === null) {
    emit("ERR NOENT");
    return;
  }
  emit(formatRun(rec));
}

function handleList(store, toks) {
  if (toks.length > 2) {
    emit("ERR BADARG");
    return;
  }
  const raw = toks.length === 2 ? toks[1] : null;
  const result = filterQuery(store, raw);
  if (result.error !== null) {
    emit("ERR " + result.error);
    return;
  }
  emit("COUNT " + result.rows.length);
  for (const rec of result.rows) {
    emit(formatRun(rec));
  }
}

function handleTop(store, toks) {
  if (toks.length !== 3) {
    emit("ERR BADARG");
    return;
  }
  const k = parseBounded(toks[1], 1, 1000);
  const key = parseKey(toks[2]);
  if (k === null || key === null) {
    emit("ERR BADARG");
    return;
  }
  const entries = topK(store, k, key);
  emit("TOP " + entries.length);
  for (const entry of entries) {
    emit("RANK " + entry[0] + " " + entry[1] + " " + entry[2]);
  }
}

function handleStats(store, toks) {
  if (toks.length !== 1) {
    emit("ERR BADARG");
    return;
  }
  const stats = summarize(store);
  for (const line of formatStats(stats)) {
    emit(line);
  }
}

function handleReset(store, history, toks) {
  if (toks.length !== 1) {
    emit("ERR BADARG");
    return;
  }
  store.reset();
  history.clear();
  emit("OK RESET");
}

function dispatch(store, history, line) {
  const toks = tokenize(line);
  if (toks.length === 0) {
    return true;
  }
  const cmd = toks[0].toUpperCase();
  if (cmd === "QUIT" || cmd === "EXIT") {
    return false;
  }
  if (cmd === "SPECIES") {
    handleSpecies(store, history, toks);
  } else if (cmd === "RUN") {
    handleRun(store, history, toks);
  } else if (cmd === "UNDO") {
    handleUndo(store, history, toks);
  } else if (cmd === "SHOW") {
    handleShow(store, toks);
  } else if (cmd === "LIST") {
    handleList(store, toks);
  } else if (cmd === "TOP") {
    handleTop(store, toks);
  } else if (cmd === "STATS") {
    handleStats(store, toks);
  } else if (cmd === "RESET") {
    handleReset(store, history, toks);
  } else {
    emit("ERR BADARG");
  }
  return true;
}

function main() {
  const text = fs.readFileSync(0, "utf8");
  const store = new Store();
  const history = new History();
  const lines = text.split("\n");
  let idx = 0;
  let running = true;
  while (idx < lines.length && running) {
    const line = lines[idx];
    idx += 1;
    if (isSpaceLine(line)) {
      continue;
    }
    running = dispatch(store, history, line);
  }
  process.stdout.write(OUT.join("\n") + (OUT.length > 0 ? "\n" : ""));
  return 0;
}

process.exitCode = main();
