"use strict";

const fs = require("fs");
const analytics = require("./analytics");
const history = require("./history");
const mutations = require("./mutations");
const parser = require("./parser");
const query = require("./query");
const ranking = require("./ranking");
const store = require("./store");

const EXIT = { stop: true };

function requireChallenge(state, cid) {
  const challenge = store.findChallenge(state, cid);
  if (challenge === undefined) {
    throw new parser.ParseError("UNKNOWN_ID");
  }
  return challenge;
}

function dispatch(state, tokens) {
  const command = tokens[0].toUpperCase();
  if (command === "QUIT") {
    if (tokens.length !== 1) {
      throw new parser.ParseError("BAD_ARGS");
    }
    return EXIT;
  }
  if (command === "CREATE") {
    return mutations.createChallenge(state, tokens);
  }
  if (command === "MISSION") {
    return mutations.addMission(state, tokens);
  }
  if (command === "LIMIT") {
    return mutations.setLimit(state, tokens);
  }
  if (command === "PLAY") {
    return mutations.addPlay(state, tokens);
  }
  if (command === "UNDO") {
    if (tokens.length !== 2) {
      throw new parser.ParseError("BAD_ARGS");
    }
    const cid = parser.parseId(tokens[1]);
    const kind = history.undoLast(state, cid);
    return ["OK UNDO " + cid + " " + kind];
  }
  if (command === "QUERY") {
    if (tokens.length !== 3) {
      throw new parser.ParseError("BAD_ARGS");
    }
    const cid = parser.parseId(tokens[1]);
    const challenge = requireChallenge(state, cid);
    return query.answer(challenge, tokens[2].toUpperCase());
  }
  if (command === "RANK") {
    if (tokens.length !== 3) {
      throw new parser.ParseError("BAD_ARGS");
    }
    const cid = parser.parseId(tokens[1]);
    const challenge = requireChallenge(state, cid);
    const limit = parser.parseInt(tokens[2], 1, 1000000);
    return ranking.rankLines(challenge, limit);
  }
  if (command === "STATS") {
    if (tokens.length !== 2) {
      throw new parser.ParseError("BAD_ARGS");
    }
    const cid = parser.parseId(tokens[1]);
    const challenge = requireChallenge(state, cid);
    return analytics.statsLines(challenge);
  }
  throw new parser.ParseError("UNKNOWN_COMMAND");
}

function run() {
  const state = store.makeState();
  const input = fs.readFileSync(0, "utf8");
  const lines = input.split(/\r?\n/);
  const outputs = [];
  for (let index = 0; index < lines.length; index += 1) {
    const tokens = parser.tokenize(lines[index]);
    if (tokens.length === 0) {
      continue;
    }
    try {
      const result = dispatch(state, tokens);
      if (result === EXIT) {
        break;
      }
      for (let item = 0; item < result.length; item += 1) {
        outputs.push(result[item]);
      }
    } catch (error) {
      if (error instanceof parser.ParseError) {
        outputs.push("ERR " + error.code);
      } else {
        outputs.push("ERR BAD_ARGS");
      }
    }
  }
  if (outputs.length > 0) {
    process.stdout.write(outputs.join("\n") + "\n");
  }
}

run();
