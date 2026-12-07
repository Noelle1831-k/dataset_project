"use strict";

// Command router and stdin -> stdout execution loop.

const fs = require("fs");
const {
  argCount,
  nameOk,
  parseBounds,
  parseInteger,
  parseNonNegative,
  tokenize,
} = require("./parser");
const { Store } = require("./store");
const { addClient, advance, advise, deleteClient } = require("./mutations");
const { recordUndo } = require("./history");
const { allocLine, clientLine, selectClients } = require("./query");
const { topK } = require("./ranking");
const { medianScore, outlierCount, statsLine, stateLine } = require("./analytics");

function handleInit(store, toks) {
  if (!argCount(toks, 3)) {
    return "ERR ARGS";
  }
  const cash = parseNonNegative(toks[1]);
  const cap = parseBounds(toks[2], 1, 200);
  if (cash === null || cap === null) {
    return "ERR RANGE";
  }
  store.reset(cash, cap);
  return "OK " + cash + " " + cap;
}

function handleAdd(store, toks) {
  if (!argCount(toks, 6)) {
    return "ERR ARGS";
  }
  const cid = parseInteger(toks[1]);
  const risk = parseBounds(toks[3], 1, 5);
  const capital = parseNonNegative(toks[4]);
  const goal = parseNonNegative(toks[5]);
  if (cid === null || cid <= 0 || risk === null || capital === null || goal === null) {
    return "ERR RANGE";
  }
  if (!nameOk(toks[2])) {
    return "ERR ARGS";
  }
  const err = addClient(store, cid, toks[2], risk, capital, goal);
  if (err !== null) {
    return "ERR " + err;
  }
  return "OK " + cid;
}

function handleAdvise(store, toks) {
  if (!argCount(toks, 6)) {
    return "ERR ARGS";
  }
  const cid = parseInteger(toks[1]);
  if (cid === null || cid <= 0) {
    return "ERR RANGE";
  }
  const alloc = [];
  let i = 2;
  while (i < 6) {
    const part = parseNonNegative(toks[i]);
    if (part === null || part > 10000) {
      return "ERR RANGE";
    }
    alloc.push(part);
    i += 1;
  }
  const total = alloc[0] + alloc[1] + alloc[2] + alloc[3];
  if (total !== 10000) {
    return "ERR SUM";
  }
  const err = advise(store, cid, alloc);
  if (err !== null) {
    return "ERR " + err;
  }
  return "OK " + cid + " " + store.find(cid).score;
}

function handleStep(store, toks) {
  if (!argCount(toks, 2)) {
    return "ERR ARGS";
  }
  const n = parseBounds(toks[1], 1, 1000);
  if (n === null) {
    return "ERR RANGE";
  }
  if (store.capacity === 0) {
    return "ERR STATE";
  }
  advance(store, n);
  return "OK " + store.tick + " " + store.wealth;
}

function handleDel(store, toks) {
  if (!argCount(toks, 2)) {
    return "ERR ARGS";
  }
  const cid = parseInteger(toks[1]);
  if (cid === null || cid <= 0) {
    return "ERR RANGE";
  }
  const err = deleteClient(store, cid);
  if (err !== null) {
    return "ERR " + err;
  }
  return "OK " + cid;
}

function handleQuery(store, toks) {
  if (!argCount(toks, 2)) {
    return "ERR ARGS";
  }
  const cid = parseInteger(toks[1]);
  if (cid === null || cid <= 0) {
    return "ERR RANGE";
  }
  const client = store.find(cid);
  if (client === null) {
    return "ERR NOTFOUND";
  }
  return clientLine(client) + "\n" + allocLine(client);
}

function handleList(store, toks) {
  let risk = null;
  if (toks.length > 1) {
    if (toks.length !== 2) {
      return "ERR ARGS";
    }
    risk = parseBounds(toks[1], 1, 5);
    if (risk === null) {
      return "ERR RANGE";
    }
  }
  const picked = selectClients(store, risk);
  if (picked.length === 0) {
    return "EMPTY";
  }
  const rows = [];
  for (const cl of picked) {
    rows.push(clientLine(cl));
  }
  return rows.join("\n");
}

function handleRank(store, toks) {
  if (!argCount(toks, 2)) {
    return "ERR ARGS";
  }
  const k = parseBounds(toks[1], 1, 200);
  if (k === null) {
    return "ERR RANGE";
  }
  const picked = topK(store, k);
  if (picked.length === 0) {
    return "EMPTY";
  }
  const rows = [];
  let pos = 1;
  for (const cl of picked) {
    rows.push(pos + " " + clientLine(cl));
    pos += 1;
  }
  return rows.join("\n");
}

function handleStats(store, toks) {
  if (!argCount(toks, 1)) {
    return "ERR ARGS";
  }
  const detail = "DETAIL " + medianScore(store) + " " + outlierCount(store);
  return statsLine(store) + "\n" + detail;
}

function dispatch(store, line) {
  const toks = tokenize(line);
  if (toks.length === 0) {
    return null;
  }
  const cmd = toks[0].toUpperCase();
  if (cmd === "INIT") {
    return handleInit(store, toks);
  }
  if (cmd === "ADDCLIENT") {
    return handleAdd(store, toks);
  }
  if (cmd === "ADVISE") {
    return handleAdvise(store, toks);
  }
  if (cmd === "STEP") {
    return handleStep(store, toks);
  }
  if (cmd === "DELCLIENT") {
    return handleDel(store, toks);
  }
  if (cmd === "QUERY") {
    return handleQuery(store, toks);
  }
  if (cmd === "LIST") {
    return handleList(store, toks);
  }
  if (cmd === "RANK") {
    return handleRank(store, toks);
  }
  if (cmd === "STATS") {
    return handleStats(store, toks);
  }
  if (cmd === "STATE") {
    if (!argCount(toks, 1)) {
      return "ERR ARGS";
    }
    return stateLine(store);
  }
  if (cmd === "UNDO") {
    if (!argCount(toks, 1)) {
      return "ERR ARGS";
    }
    const kind = recordUndo(store);
    if (kind === null) {
      return "ERR EMPTY";
    }
    return "OK UNDO " + kind;
  }
  return "ERR SYNTAX";
}

function main() {
  const store = new Store();
  const data = fs.readFileSync(0, "utf8");
  const lines = data.split("\n");
  for (const raw of lines) {
    const line = raw.trim();
    if (!line) {
      continue;
    }
    if (line.toUpperCase() === "QUIT") {
      break;
    }
    let out = null;
    try {
      out = dispatch(store, line);
    } catch (err) {
      out = "ERR STATE";
    }
    if (out !== null) {
      console.log(out);
    }
  }
}

main();
