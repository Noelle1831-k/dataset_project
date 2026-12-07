"use strict";

const fs = require("fs");
const { rosterStats } = require("./analytics");
const { History } = require("./history");
const { addCharacter, deleteCharacter, updateCharacter, formParty, evalParty, undoAction } = require("./mutations");
const { tokenize, parseTop, inRange } = require("./parser");
const { byClass, partyIds, queryKind } = require("./query");
const { topK } = require("./ranking");
const { Store } = require("./store");

function formatChar(prefix, ch) {
  return prefix + " " + ch.id + " " + ch.name + " " + ch.cls + " " + ch.power + " " + ch.synergy;
}

function runQuery(store, tokens) {
  const kind = queryKind(tokens);
  if (kind === null) {
    if (tokens.length >= 2 && tokens[1] === "CLASS") {
      return ["ERR CLASS"];
    }
    return ["ERR ARGS"];
  }
  if (kind.mode === "party") {
    const ids = partyIds(store);
    const lines = ["QUERY " + ids.length];
    for (let i = 0; i < ids.length; i += 1) {
      lines.push("P " + ids[i]);
    }
    return lines;
  }
  const matches = byClass(store.roster, kind.cls);
  const lines = ["QUERY " + matches.length];
  for (let i = 0; i < matches.length; i += 1) {
    lines.push(formatChar("C", matches[i]));
  }
  return lines;
}

function runTop(store, tokens) {
  const k = parseTop(tokens);
  if (k === null) {
    return ["ERR ARGS"];
  }
  if (!inRange(k, 0, 999)) {
    return ["ERR RANGE"];
  }
  const picked = topK(store.roster, k);
  const lines = ["TOP " + picked.length];
  for (let i = 0; i < picked.length; i += 1) {
    lines.push(formatChar("T", picked[i]));
  }
  return lines;
}

function dispatch(store, history, tokens) {
  const cmd = tokens[0];
  if (cmd === "ADD") {
    return addCharacter(store, history, tokens);
  }
  if (cmd === "DEL") {
    return deleteCharacter(store, history, tokens);
  }
  if (cmd === "SET") {
    return updateCharacter(store, history, tokens);
  }
  if (cmd === "FORM") {
    return formParty(store, history, tokens);
  }
  if (cmd === "EVAL") {
    if (tokens.length !== 1) {
      return ["ERR ARGS"];
    }
    return evalParty(store);
  }
  if (cmd === "UNDO") {
    return undoAction(store, history, tokens);
  }
  if (cmd === "INIT") {
    if (tokens.length !== 1) {
      return ["ERR ARGS"];
    }
    store.reset();
    history.reset();
    return ["INIT OK"];
  }
  if (cmd === "QUERY") {
    return runQuery(store, tokens);
  }
  if (cmd === "TOP") {
    return runTop(store, tokens);
  }
  if (cmd === "STATS") {
    if (tokens.length !== 1) {
      return ["ERR ARGS"];
    }
    return ["STATS " + rosterStats(store.roster).join(" ")];
  }
  return ["ERR UNKNOWN"];
}

function main() {
  const store = new Store();
  const history = new History();
  const input = fs.readFileSync(0, "utf8");
  const lines = input.split(/\r?\n/);
  const output = [];
  for (let i = 0; i < lines.length; i += 1) {
    const tokens = tokenize(lines[i]);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0] === "QUIT") {
      break;
    }
    const responses = dispatch(store, history, tokens);
    for (let r = 0; r < responses.length; r += 1) {
      output.push(responses[r]);
    }
  }
  if (output.length > 0) {
    process.stdout.write(output.join("\n") + "\n");
  }
  return 0;
}

main();
