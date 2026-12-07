"use strict";

const fs = require("fs");
const analytics = require("./analytics");
const historyApi = require("./history");
const mutations = require("./mutations");
const parser = require("./parser");
const query = require("./query");
const ranking = require("./ranking");
const storeApi = require("./store");

function doInit(tokens, store, history) {
  if (tokens.length !== 2) {
    return { lines: ["ERR BAD_ARGS"], stop: false };
  }
  const capacity = parser.parseIntStrict(tokens[1], 1, 1000);
  if (capacity === null) {
    return { lines: ["ERR BAD_NUM"], stop: false };
  }
  storeApi.resetStore(store, capacity);
  historyApi.clearHistory(history);
  return { lines: ["OK INIT " + String(capacity)], stop: false };
}

function doAdd(tokens, store, history) {
  if (tokens.length !== 7) {
    return { lines: ["ERR BAD_ARGS"], stop: false };
  }
  const pid = parser.parseId(tokens[1]);
  const name = parser.parseName(tokens[2]);
  const skill = parser.parseIntStrict(tokens[3], 0, 1000);
  const form = parser.parseIntStrict(tokens[4], 0, 1000);
  const exp = parser.parseIntStrict(tokens[5], 0, 1000);
  const strategy = tokens[6];
  if (pid === null || skill === null || form === null || exp === null) {
    return { lines: ["ERR BAD_NUM"], stop: false };
  }
  if (name === null) {
    return { lines: ["ERR BAD_NAME"], stop: false };
  }
  if (!parser.isStrategy(strategy)) {
    return { lines: ["ERR BAD_TYPE"], stop: false };
  }
  const result = mutations.addPlayer(store, pid, name, skill, form, exp, strategy);
  if (result.status !== "OK") {
    return { lines: ["ERR " + result.code], stop: false };
  }
  historyApi.pushAdd(history, pid);
  return { lines: ["OK ADD " + String(pid) + " " + result.player.name], stop: false };
}

function doRecord(tokens, store, history) {
  if (tokens.length !== 4) {
    return { lines: ["ERR BAD_ARGS"], stop: false };
  }
  const pid = parser.parseId(tokens[1]);
  const gtype = tokens[2];
  const actual = parser.parseIntStrict(tokens[3], 0, 1000);
  if (pid === null || actual === null) {
    return { lines: ["ERR BAD_NUM"], stop: false };
  }
  if (!parser.isGameType(gtype)) {
    return { lines: ["ERR BAD_TYPE"], stop: false };
  }
  const current = storeApi.findPlayer(store, pid);
  const before = current === null ? null : Object.assign({}, current);
  const result = mutations.recordResult(store, pid, gtype, actual);
  if (result.status !== "OK") {
    return { lines: ["ERR " + result.code], stop: false };
  }
  historyApi.pushRecord(history, pid, before);
  const detail = result.detail;
  return {
    lines: ["OK RECORD " + String(detail.pid) + " " + String(actual) + " " + String(detail.games) + " bias=" + String(detail.bias)],
    stop: false,
  };
}

function doPredict(tokens, store) {
  if (tokens.length < 4) {
    return { lines: ["ERR BAD_ARGS"], stop: false };
  }
  const gtype = tokens[1];
  if (!parser.isGameType(gtype)) {
    return { lines: ["ERR BAD_TYPE"], stop: false };
  }
  const count = parser.parseIntStrict(tokens[2], 1, 1000);
  if (count === null) {
    return { lines: ["ERR BAD_NUM"], stop: false };
  }
  const rawIds = tokens.slice(3);
  if (rawIds.length !== count) {
    return { lines: ["ERR BAD_ARGS"], stop: false };
  }
  const ids = [];
  for (const text of rawIds) {
    const pid = parser.parseId(text);
    if (pid === null) {
      return { lines: ["ERR BAD_NUM"], stop: false };
    }
    ids.push(pid);
  }
  if (mutations.duplicateSelection(ids)) {
    return { lines: ["ERR BAD_ARGS"], stop: false };
  }
  const players = [];
  for (const pid of ids) {
    const player = storeApi.findPlayer(store, pid);
    if (player === null) {
      return { lines: ["ERR NO_PLAYER"], stop: false };
    }
    players.push(player);
  }
  return { lines: ranking.renderRanking(ranking.rankPlayers(players, gtype, count), gtype), stop: false };
}

function doFind(tokens, store) {
  if (tokens.length !== 3) {
    return { lines: ["ERR BAD_ARGS"], stop: false };
  }
  const low = parser.parseIntStrict(tokens[1], 0, 1000);
  const high = parser.parseIntStrict(tokens[2], 0, 1000);
  if (low === null || high === null || low > high) {
    return { lines: ["ERR BAD_NUM"], stop: false };
  }
  return { lines: query.renderMatches(query.findPlayers(store, low, high)), stop: false };
}

function dispatch(tokens, store, history) {
  const cmd = tokens[0];
  if (cmd === "QUIT") {
    return { lines: [], stop: true };
  }
  if (cmd === "INIT") {
    return doInit(tokens, store, history);
  }
  if (!store.initialized) {
    return { lines: ["ERR NO_INIT"], stop: false };
  }
  if (cmd === "ADD") {
    return doAdd(tokens, store, history);
  } else if (cmd === "RECORD") {
    return doRecord(tokens, store, history);
  } else if (cmd === "PREDICT") {
    return doPredict(tokens, store);
  } else if (cmd === "FIND") {
    return doFind(tokens, store);
  } else if (cmd === "STATS") {
    if (tokens.length !== 1) {
      return { lines: ["ERR BAD_ARGS"], stop: false };
    }
    return { lines: [analytics.statsLine(store)], stop: false };
  } else if (cmd === "UNDO") {
    if (tokens.length !== 1) {
      return { lines: ["ERR BAD_ARGS"], stop: false };
    }
    const result = historyApi.performUndo(store, history);
    if (result.status !== "OK") {
      return { lines: ["ERR " + result.kind], stop: false };
    }
    return { lines: ["OK UNDO " + result.kind + " " + String(result.pid)], stop: false };
  }
  return { lines: ["ERR UNKNOWN_CMD"], stop: false };
}

function run(data) {
  const store = storeApi.newStore();
  const history = historyApi.newHistory();
  const lines = data.split("\n");
  let index = 0;
  while (index < lines.length) {
    const tokens = parser.splitTokens(lines[index]);
    index += 1;
    if (tokens.length === 0) {
      continue;
    }
    const result = dispatch(tokens, store, history);
    for (const text of result.lines) {
      console.log(text);
    }
    if (result.stop) {
      break;
    }
  }
  return 0;
}

function main() {
  const data = fs.readFileSync(0, "utf8");
  return run(data);
}

if (require.main === module) {
  main();
}

module.exports = { dispatch, run, main, doInit, doAdd, doRecord, doPredict, doFind };
