"use strict";

const fs = require("fs");
const P = require("./parser");
const store = require("./store");
const mutations = require("./mutations");
const history = require("./history");
const query = require("./query");
const ranking = require("./ranking");
const analytics = require("./analytics");

function handleLine(state, tokens) {
  const cmd = P.commandOf(tokens);
  const mutated = mutations.apply(state, cmd, tokens);
  if (mutated !== null) {
    return mutated;
  }
  if (cmd === "UNDO") {
    return history.handle(state, tokens);
  }
  if (cmd === "LIST") {
    return query.handle(state, tokens);
  }
  if (cmd === "TOP") {
    return ranking.handle(state, tokens);
  }
  if (cmd === "STATS") {
    return analytics.stats(state, tokens);
  }
  if (cmd === "EXPORT") {
    return analytics.handle(state, tokens);
  }
  return ["ERR E_CMD"];
}

function run(lines) {
  const state = store.newState();
  const out = [];
  for (const raw of lines) {
    const tokens = P.tokenize(raw);
    if (!tokens.length) {
      continue;
    }
    if (P.commandOf(tokens) === "QUIT") {
      break;
    }
    const chunk = handleLine(state, tokens);
    for (const line of chunk) {
      out.push(line);
    }
  }
  return out;
}

function main() {
  const data = fs.readFileSync(0, "utf8");
  const out = run(data.split("\n"));
  if (out.length > 0) {
    console.log(out.join("\n"));
  }
}

main();

module.exports = { handleLine, run };
