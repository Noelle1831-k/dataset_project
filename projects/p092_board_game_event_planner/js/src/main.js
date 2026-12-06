"use strict";

const fs = require("fs");
const parser = require("./parser");
const store = require("./store");
const history = require("./history");
const mutations = require("./mutations");
const query = require("./query");
const ranking = require("./ranking");
const analytics = require("./analytics");

const MUTATING = {
  EVENT: mutations.cmdEvent,
  PLAYER: mutations.cmdPlayer,
  GAME: mutations.cmdGame,
  JOIN: mutations.cmdJoin,
  LEAVE: mutations.cmdLeave,
  ASSIGN: mutations.cmdAssign,
};

const READ_ONLY = {
  QUERY: query.cmdQuery,
  RECOMMEND: ranking.cmdRecommend,
};

function execute(state, hist, line) {
  const tokens = parser.tokenize(line);
  if (tokens.length === 0) {
    return { quit: false, lines: [], state };
  }
  const word = tokens[0].toUpperCase();
  if (word === "QUIT") {
    return { quit: true, lines: [], state };
  }
  if (word === "STATS") {
    if (!parser.arity(tokens, 1)) {
      return { quit: false, lines: ["ERR BAD_ARGS"], state };
    }
    return { quit: false, lines: analytics.cmdStats(state, hist).lines, state };
  }
  if (word === "UNDO") {
    if (!parser.arity(tokens, 1)) {
      return { quit: false, lines: ["ERR BAD_ARGS"], state };
    }
    const result = history.undo(hist, state);
    return { quit: false, lines: result.lines, state: result.state };
  }
  if (Object.prototype.hasOwnProperty.call(READ_ONLY, word)) {
    const result = READ_ONLY[word](state, tokens);
    return { quit: false, lines: result.lines, state };
  }
  if (!Object.prototype.hasOwnProperty.call(MUTATING, word)) {
    return { quit: false, lines: ["ERR UNKNOWN_CMD"], state };
  }
  const snap = store.snapshot(state);
  const result = MUTATING[word](state, tokens);
  if (result.ok) {
    history.record(hist, word, snap);
  }
  return { quit: false, lines: result.lines, state };
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  const lines = input.split("\n");
  let state = store.initState();
  const hist = history.makeHistory();
  for (let i = 0; i < lines.length; i += 1) {
    const outcome = execute(state, hist, lines[i]);
    state = outcome.state;
    if (outcome.quit) {
      break;
    }
    if (outcome.lines.length > 0) {
      process.stdout.write(outcome.lines.join("\n") + "\n");
    }
  }
  return 0;
}

if (require.main === module) {
  process.exit(main());
}

module.exports = { execute, main };
