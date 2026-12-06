"use strict";

const fs = require("fs");

const { tokenize, isUid, isName, skillIndex, parseInteger, inRange } = require("./parser");
const { Store } = require("./store");
const { History } = require("./history");
const { createUser, applyScore, applyLog, setGoal, deleteUser } = require("./mutations");
const { topUsers, formatRank } = require("./ranking");
const { statsReport } = require("./analytics");

const ERR_CMD = "ERR CMD";
const ERR_ARG = "ERR ARG";
const ERR_SYNTAX = "ERR SYNTAX";
const ERR_RANGE = "ERR RANGE";
const STOP_WORDS = ["QUIT", "quit", "EOF"];

function handleUser(store, history, tokens, out) {
  if (tokens.length !== 3) {
    out.push(ERR_ARG);
    return;
  }
  const uid = tokens[1];
  const name = tokens[2];
  if (!isUid(uid) || !isName(name)) {
    out.push(ERR_SYNTAX);
    return;
  }
  const err = createUser(store, history, uid, name);
  if (err !== null) {
    out.push(err);
    return;
  }
  out.push("OK USER " + uid);
}

function handleScore(store, history, tokens, out) {
  if (tokens.length !== 4) {
    out.push(ERR_ARG);
    return;
  }
  const uid = tokens[1];
  if (!isUid(uid)) {
    out.push(ERR_SYNTAX);
    return;
  }
  const skill = skillIndex(tokens[2]);
  if (skill < 0) {
    out.push(ERR_SYNTAX);
    return;
  }
  const delta = parseInteger(tokens[3]);
  if (delta === null) {
    out.push(ERR_SYNTAX);
    return;
  }
  if (!inRange(delta, -100, 100)) {
    out.push(ERR_RANGE);
    return;
  }
  const result = applyScore(store, history, uid, skill, delta);
  if (result.err !== null) {
    out.push(result.err);
    return;
  }
  out.push("OK SCORE " + uid + " " + tokens[2] + " " + String(result.value));
}

function handleLog(store, history, tokens, out) {
  if (tokens.length !== 4) {
    out.push(ERR_ARG);
    return;
  }
  const uid = tokens[1];
  if (!isUid(uid)) {
    out.push(ERR_SYNTAX);
    return;
  }
  const skill = skillIndex(tokens[2]);
  if (skill < 0) {
    out.push(ERR_SYNTAX);
    return;
  }
  const minutes = parseInteger(tokens[3]);
  if (minutes === null) {
    out.push(ERR_SYNTAX);
    return;
  }
  if (!inRange(minutes, 1, 600)) {
    out.push(ERR_RANGE);
    return;
  }
  const result = applyLog(store, history, uid, skill, minutes);
  if (result.err !== null) {
    out.push(result.err);
    return;
  }
  out.push("OK LOG " + uid + " " + tokens[2] + " " + String(result.value));
}

function handleGoal(store, history, tokens, out) {
  if (tokens.length !== 4) {
    out.push(ERR_ARG);
    return;
  }
  const uid = tokens[1];
  if (!isUid(uid)) {
    out.push(ERR_SYNTAX);
    return;
  }
  const skill = skillIndex(tokens[2]);
  if (skill < 0) {
    out.push(ERR_SYNTAX);
    return;
  }
  const target = parseInteger(tokens[3]);
  if (target === null) {
    out.push(ERR_SYNTAX);
    return;
  }
  if (!inRange(target, 0, 1000)) {
    out.push(ERR_RANGE);
    return;
  }
  const err = setGoal(store, history, uid, skill, target);
  if (err !== null) {
    out.push(err);
    return;
  }
  out.push("OK GOAL " + uid + " " + tokens[2] + " " + String(target));
}

function handleDel(store, history, tokens, out) {
  if (tokens.length !== 2) {
    out.push(ERR_ARG);
    return;
  }
  const uid = tokens[1];
  if (!isUid(uid)) {
    out.push(ERR_SYNTAX);
    return;
  }
  const result = deleteUser(store, history, uid);
  if (result.err !== null) {
    out.push(result.err);
    return;
  }
  out.push("OK DEL " + uid + " " + result.name);
}

function handleUndo(store, history, tokens, out) {
  if (tokens.length !== 2) {
    out.push(ERR_ARG);
    return;
  }
  const count = parseInteger(tokens[1]);
  if (count === null) {
    out.push(ERR_SYNTAX);
    return;
  }
  if (!inRange(count, 1, 100)) {
    out.push(ERR_RANGE);
    return;
  }
  const done = history.undo(store, count);
  out.push("OK UNDO " + String(done));
}

function handleTop(store, history, tokens, out) {
  if (tokens.length !== 3) {
    out.push(ERR_ARG);
    return;
  }
  const limit = parseInteger(tokens[1]);
  if (limit === null) {
    out.push(ERR_SYNTAX);
    return;
  }
  if (!inRange(limit, 1, 100)) {
    out.push(ERR_RANGE);
    return;
  }
  const skill = skillIndex(tokens[2]);
  if (skill < 0) {
    out.push(ERR_SYNTAX);
    return;
  }
  if (store.count() === 0) {
    out.push("EMPTY");
    return;
  }
  const ranked = topUsers(store, skill, limit);
  let rank = 1;
  for (const user of ranked) {
    out.push(formatRank(rank, user, skill));
    rank += 1;
  }
}

function handleStats(store, history, tokens, out) {
  if (tokens.length !== 1) {
    out.push(ERR_ARG);
    return;
  }
  const lines = statsReport(store, history.depth());
  for (const line of lines) {
    out.push(line);
  }
}

function dispatch(store, history, tokens, out) {
  const verb = tokens[0];
  if (verb === "USER") {
    handleUser(store, history, tokens, out);
  } else if (verb === "SCORE") {
    handleScore(store, history, tokens, out);
  } else if (verb === "LOG") {
    handleLog(store, history, tokens, out);
  } else if (verb === "GOAL") {
    handleGoal(store, history, tokens, out);
  } else if (verb === "DEL") {
    handleDel(store, history, tokens, out);
  } else if (verb === "UNDO") {
    handleUndo(store, history, tokens, out);
  } else if (verb === "TOP") {
    handleTop(store, history, tokens, out);
  } else if (verb === "STATS") {
    handleStats(store, history, tokens, out);
  } else {
    out.push(ERR_CMD);
  }
}

function run(lines) {
  const store = new Store();
  const history = new History();
  const out = [];
  for (const raw of lines) {
    const tokens = tokenize(raw);
    if (tokens.length === 0) {
      continue;
    }
    if (STOP_WORDS.indexOf(tokens[0]) >= 0) {
      break;
    }
    dispatch(store, history, tokens, out);
  }
  return out;
}

function main() {
  const data = fs.readFileSync(0, "utf8");
  const lines = data.split("\n");
  for (const line of run(lines)) {
    process.stdout.write(line + "\n");
  }
}

main();
