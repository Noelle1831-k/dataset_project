"use strict";

const fs = require("fs");

const pr = require("./parser");
const st = require("./store");
const mu = require("./mutations");
const hi = require("./history");
const qu = require("./query");
const rk = require("./ranking");
const an = require("./analytics");

function runCommand(tokens, state) {
  const store = state.store;
  const history = state.history;
  const cmd = tokens[0];
  if (!pr.isCommandWord(cmd)) {
    return [pr.fail("CMD")];
  }

  if (cmd === "FRAME") {
    if (!pr.wantedArity(tokens, 7)) {
      return [pr.fail("ARGS")];
    }
    const width = pr.parseRanged(tokens[4], 1, 9999);
    if (!width.ok) {
      return [pr.fail("RANGE")];
    }
    const height = pr.parseRanged(tokens[5], 1, 9999);
    if (!height.ok) {
      return [pr.fail("RANGE")];
    }
    const rating = pr.parseRanged(tokens[6], 0, 10000);
    if (!rating.ok) {
      return [pr.fail("RANGE")];
    }
    return [mu.addFrame(store, history, tokens[1], tokens[2], tokens[3], width.value, height.value, rating.value)];
  }

  if (cmd === "CATEGORY") {
    if (!pr.wantedArity(tokens, 3)) {
      return [pr.fail("ARGS")];
    }
    return [mu.addCategory(store, history, tokens[1], tokens[2])];
  }

  if (cmd === "TAG") {
    if (!pr.wantedArity(tokens, 3)) {
      return [pr.fail("ARGS")];
    }
    return [mu.addTag(store, history, tokens[1], tokens[2])];
  }

  if (cmd === "UPDATE") {
    if (!pr.wantedArity(tokens, 3)) {
      return [pr.fail("ARGS")];
    }
    const rating = pr.parseRanged(tokens[2], 0, 10000);
    if (!rating.ok) {
      return [pr.fail("RANGE")];
    }
    return [mu.updateRating(store, history, tokens[1], rating.value)];
  }

  if (cmd === "DELETE") {
    if (!pr.wantedArity(tokens, 2)) {
      return [pr.fail("ARGS")];
    }
    return [mu.deleteFrame(store, history, tokens[1])];
  }

  if (cmd === "SEARCH") {
    if (!pr.wantedArity(tokens, 4)) {
      return [pr.fail("ARGS")];
    }
    const floor = pr.parseRanged(tokens[2], 0, 10000);
    if (!floor.ok) {
      return [pr.fail("RANGE")];
    }
    const result = qu.search(store, tokens[1], floor.value, tokens[3]);
    return [result.head].concat(result.lines);
  }

  if (cmd === "APPLY") {
    if (!pr.wantedArity(tokens, 3)) {
      return [pr.fail("ARGS")];
    }
    return [mu.applyFrame(store, history, tokens[1], tokens[2])];
  }

  if (cmd === "RANK") {
    if (!pr.wantedArity(tokens, 2)) {
      return [pr.fail("ARGS")];
    }
    const k = pr.parseDigits(tokens[1]);
    if (!k.ok) {
      return [pr.fail("RANGE")];
    }
    const result = rk.rank(store, k.value);
    return [result.head].concat(result.lines);
  }

  if (cmd === "STATS") {
    if (!pr.wantedArity(tokens, 1)) {
      return [pr.fail("ARGS")];
    }
    const result = an.stats(store);
    return [result.line, result.detail];
  }

  if (cmd === "HISTORY") {
    if (!pr.wantedArity(tokens, 1)) {
      return [pr.fail("ARGS")];
    }
    const result = hi.render(history, 64);
    return [result.head].concat(result.lines);
  }

  if (cmd === "UNDO") {
    if (!pr.wantedArity(tokens, 1)) {
      return [pr.fail("ARGS")];
    }
    return [mu.undoLast(store, history)];
  }

  if (cmd === "CATLIST") {
    if (!pr.wantedArity(tokens, 2)) {
      return [pr.fail("ARGS")];
    }
    const result = qu.byCategory(store, tokens[1]);
    return [result.head].concat(result.lines);
  }

  if (cmd === "TAGSCAN") {
    if (!pr.wantedArity(tokens, 2)) {
      return [pr.fail("ARGS")];
    }
    const result = qu.tagScan(store, tokens[1]);
    return [result.head].concat(result.lines);
  }

  if (cmd === "PHOTO") {
    if (!pr.wantedArity(tokens, 2)) {
      return [pr.fail("ARGS")];
    }
    return [qu.photoLookup(store, tokens[1])];
  }

  return [pr.fail("CMD")];
}

function main() {
  const state = { store: new st.Store(), history: new hi.History() };
  const data = fs.readFileSync(0, "utf8");
  for (const raw of data.split("\n")) {
    const tokens = pr.tokenize(raw);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0] === "QUIT") {
      break;
    }
    for (const line of runCommand(tokens, state)) {
      console.log(line);
    }
  }
  return 0;
}

process.exitCode = main();

module.exports = { runCommand, main };
