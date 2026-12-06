"use strict";

const fs = require("fs");
const P = require("./parser");
const S = require("./store");
const M = require("./mutations");
const H = require("./history");
const Q = require("./query");
const R = require("./ranking");
const A = require("./analytics");

const out = [];

function emit(text) {
  out.push(text);
}

function cmdAdd(store, tokens) {
  const code = M.applyAdd(store, tokens);
  if (code !== null) {
    emit("ERR " + code);
    return;
  }
  emit("OK ADD " + tokens[1]);
}

function cmdUpdate(store, tokens) {
  const code = M.applyUpdate(store, tokens);
  if (code !== null) {
    emit("ERR " + code);
    return;
  }
  emit("OK UPDATE " + tokens[1]);
}

function cmdDelete(store, tokens) {
  const code = M.applyDelete(store, tokens);
  if (code !== null) {
    emit("ERR " + code);
    return;
  }
  emit("OK DEL " + tokens[1]);
}

function cmdList(store, tokens) {
  if (tokens.length !== 4) {
    emit("ERR E_ARGS");
    return;
  }
  const cons = tokens[1];
  if (cons !== "*" && !P.validToken(cons, P.CONS_MAX)) {
    emit("ERR E_ARGS");
    return;
  }
  const low = P.parseIntStrict(tokens[2]);
  const high = P.parseIntStrict(tokens[3]);
  if (low === null || high === null) {
    emit("ERR E_ARGS");
    return;
  }
  const rows = Q.listRange(store, cons, low, high);
  emit("COUNT " + rows.length);
  for (let i = 0; i < rows.length; i += 1) {
    const star = rows[i];
    emit("STAR " + star.sid + " " + star.name + " " + star.mag
      + " " + star.ra + " " + star.dec + " " + star.cons);
  }
}

function cmdRank(store, tokens) {
  if (tokens.length !== 3) {
    emit("ERR E_ARGS");
    return;
  }
  const k = P.parseIntStrict(tokens[1]);
  if (k === null) {
    emit("ERR E_ARGS");
    return;
  }
  if (k < 0 || k > 10000) {
    emit("ERR E_DOMAIN");
    return;
  }
  const key = tokens[2];
  if (R.RANK_KEYS.indexOf(key) < 0) {
    emit("ERR E_PARAM");
    return;
  }
  const rows = R.topK(store, k, key);
  emit("RANK " + rows.length);
  for (let i = 0; i < rows.length; i += 1) {
    const star = rows[i];
    emit("RANK " + (i + 1) + " " + star.sid + " " + R.keyValue(star, key));
  }
}

function cmdZoom(store, tokens) {
  if (tokens.length !== 5) {
    emit("ERR E_ARGS");
    return;
  }
  const box = [];
  for (let i = 1; i <= 4; i += 1) {
    const value = P.parseIntStrict(tokens[i]);
    if (value === null) {
      emit("ERR E_ARGS");
      return;
    }
    box.push(value);
  }
  if (box[0] < 0 || box[1] > 360000 || box[2] < -90000 || box[3] > 90000) {
    emit("ERR E_DOMAIN");
    return;
  }
  const hit = Q.zoomBox(store, box[0], box[1], box[2], box[3]);
  const label = hit[1] === null ? "-" : hit[1].sid;
  emit("ZOOM " + hit[0] + " " + label);
}

function cmdStats(store, tokens) {
  if (tokens.length !== 2) {
    emit("ERR E_ARGS");
    return;
  }
  const cons = tokens[1];
  if (cons !== "*" && !P.validToken(cons, P.CONS_MAX)) {
    emit("ERR E_ARGS");
    return;
  }
  const parts = A.summarize(store, cons);
  emit("STATS " + parts.join(" "));
}

function cmdUndo(store, tokens) {
  if (tokens.length !== 2) {
    emit("ERR E_ARGS");
    return;
  }
  const count = P.parseIntStrict(tokens[1]);
  if (count === null) {
    emit("ERR E_ARGS");
    return;
  }
  if (count < 0 || count > 100000) {
    emit("ERR E_DOMAIN");
    return;
  }
  const applied = H.undo(store, count);
  emit("UNDO " + applied + " " + H.pending(store));
}

function dispatch(store, line) {
  const tokens = P.tokenize(line);
  if (tokens.length === 0) {
    return true;
  }
  const head = tokens[0];
  if (head === "QUIT") {
    return false;
  }
  if (head === "ADD") {
    cmdAdd(store, tokens);
  } else if (head === "UPDATE") {
    cmdUpdate(store, tokens);
  } else if (head === "DEL") {
    cmdDelete(store, tokens);
  } else if (head === "LIST") {
    cmdList(store, tokens);
  } else if (head === "RANK") {
    cmdRank(store, tokens);
  } else if (head === "ZOOM") {
    cmdZoom(store, tokens);
  } else if (head === "STATS") {
    cmdStats(store, tokens);
  } else if (head === "UNDO") {
    cmdUndo(store, tokens);
  } else {
    emit("ERR E_CMD");
  }
  return true;
}

function main() {
  const store = new S.Store();
  let data = "";
  try {
    data = fs.readFileSync(0, "utf8");
  } catch (err) {
    data = "";
  }
  const lines = data.split("\n");
  let running = true;
  let index = 0;
  while (running && index < lines.length) {
    const line = lines[index].trim();
    index += 1;
    if (line === "") {
      continue;
    }
    running = dispatch(store, line);
  }
  if (out.length > 0) {
    process.stdout.write(out.join("\n") + "\n");
  }
  return 0;
}

process.exitCode = main();
