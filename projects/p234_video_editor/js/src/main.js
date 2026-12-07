"use strict";

const fs = require("fs");
const parser = require("./parser");
const { Store } = require("./store");
const { History } = require("./history");
const mutations = require("./mutations");
const query = require("./query");
const ranking = require("./ranking");
const analytics = require("./analytics");

const MUTATING = ["ADD", "TRIM", "MERGE", "EFFECT", "AUDIO", "OVERLAY"];

function fail(code) {
  console.log(`ERR ${code}`);
}

function parseTime(token) {
  return parser.parseBounded(token, 0, parser.MAX_TIME);
}

function parseSpan(tokens, store) {
  if (tokens.length !== 3) {
    return null;
  }
  const low = parseTime(tokens[1]);
  const high = parseTime(tokens[2]);
  if (low === null || high === null || low > high) {
    return null;
  }
  return { low, high };
}

function handleMutation(store, tokens) {
  const command = tokens[0];
  if (command === "ADD" && tokens.length === 6) {
    const start = parseTime(tokens[2]);
    const duration = parser.parseBounded(tokens[3], 1, parser.MAX_TIME);
    const gain = parser.parseBounded(tokens[5], -parser.MAX_GAIN, parser.MAX_GAIN);
    if (!parser.validId(tokens[1]) || start === null || duration === null ||
        !parser.validKind(tokens[4]) || gain === null) {
      return "ARG";
    }
    return mutations.addClip(store, tokens[1], start, duration, tokens[4], gain);
  }
  if (command === "TRIM" && tokens.length === 3) {
    const duration = parser.parseBounded(tokens[2], 1, parser.MAX_TIME);
    if (!parser.validId(tokens[1]) || duration === null) {
      return "ARG";
    }
    return mutations.trimClip(store, tokens[1], duration);
  }
  if (command === "MERGE" && tokens.length === 4) {
    for (let index = 1; index <= 3; index += 1) {
      if (!parser.validId(tokens[index])) {
        return "ARG";
      }
    }
    return mutations.mergeClips(store, tokens[1], tokens[2], tokens[3]);
  }
  if (command === "EFFECT" && tokens.length === 4) {
    const intensity = parser.parseBounded(tokens[3], 0, parser.MAX_INTENSITY);
    if (!parser.validId(tokens[1]) || !parser.validFilter(tokens[2]) || intensity === null) {
      return "ARG";
    }
    return mutations.effectClip(store, tokens[1], tokens[2], intensity);
  }
  if (command === "AUDIO" && tokens.length === 3) {
    const gain = parser.parseBounded(tokens[2], -parser.MAX_GAIN, parser.MAX_GAIN);
    if (!parser.validId(tokens[1]) || gain === null) {
      return "ARG";
    }
    return mutations.audioClip(store, tokens[1], gain);
  }
  if (command === "OVERLAY" && tokens.length === 3) {
    const count = parser.parseBounded(tokens[2], 0, parser.MAX_OVERLAYS);
    if (!parser.validId(tokens[1]) || count === null) {
      return "ARG";
    }
    return mutations.overlayClip(store, tokens[1], count);
  }
  return "SYNTAX";
}

function dispatch(store, undoStack, tokens) {
  const command = tokens[0];
  if (command === "UNDO") {
    if (tokens.length !== 1) {
      fail("SYNTAX");
      return;
    }
    const action = undoStack.undo(store);
    if (action === null) {
      fail("NOTHING");
    } else {
      console.log(`OK UNDO ${action}`);
    }
    return;
  }
  if (command === "QUERY") {
    const span = parseSpan(tokens, store);
    if (span === null) {
      fail(tokens.length === 3 ? "ARG" : "SYNTAX");
    } else {
      query.renderQuery(store, span.low, span.high);
    }
    return;
  }
  if (command === "RANK") {
    let limit = null;
    if (tokens.length === 2) {
      limit = parser.parseBounded(tokens[1], 1, 1000000);
    }
    if (limit === null) {
      fail(tokens.length === 2 ? "ARG" : "SYNTAX");
    } else {
      ranking.renderRank(store, limit);
    }
    return;
  }
  if (command === "STATS") {
    if (tokens.length !== 1) {
      fail("SYNTAX");
    } else {
      analytics.renderStats(store);
    }
    return;
  }
  if (command === "EXPORT") {
    const span = parseSpan(tokens, store);
    if (span === null) {
      fail(tokens.length === 3 ? "ARG" : "SYNTAX");
    } else {
      analytics.renderExport(store, span.low, span.high);
    }
    return;
  }
  if (!MUTATING.includes(command)) {
    fail("SYNTAX");
    return;
  }
  undoStack.record(store, command);
  const result = handleMutation(store, tokens);
  if (result !== null) {
    undoStack.discardLast();
    fail(result);
    return;
  }
  if (command === "ADD") {
    console.log(`OK ADD ${tokens[1]}`);
  } else if (command === "TRIM") {
    console.log(`OK TRIM ${tokens[1]}`);
  } else if (command === "MERGE") {
    console.log(`OK MERGE ${tokens[3]}`);
  } else if (command === "EFFECT") {
    console.log(`OK EFFECT ${tokens[1]}`);
  } else if (command === "AUDIO") {
    console.log(`OK AUDIO ${tokens[1]}`);
  } else {
    console.log(`OK OVERLAY ${tokens[1]}`);
  }
}

function main() {
  const store = new Store();
  const undoStack = new History();
  const lines = fs.readFileSync(0, "utf8").split(/\r?\n/);
  for (const raw of lines) {
    const line = raw.trim();
    if (line.length === 0) {
      continue;
    }
    const tokens = parser.splitTokens(line);
    if (tokens[0] === "QUIT") {
      break;
    }
    dispatch(store, undoStack, tokens);
  }
  return 0;
}

main();
