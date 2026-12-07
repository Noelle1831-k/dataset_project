const fs = require("fs");
const { tokenize, parseIntStrict, commandOf, arity } = require("./parser");
const { resetState } = require("./store");
const history = require("./history");
const mutations = require("./mutations");
const query = require("./query");
const ranking = require("./ranking");

function cmdInit(state, tokens) {
  if (!arity(tokens, 2)) {
    console.log("ERR SYNTAX");
    return state;
  }
  const capital = parseIntStrict(tokens[1], 0, 1000000000);
  if (capital === null) {
    console.log("ERR ARG");
    return state;
  }
  history.resetHistory();
  console.log(`OK INIT ${capital}`);
  return resetState(capital);
}

function dispatch(state, tokens) {
  const cmd = commandOf(tokens[0]);
  if (cmd === null) {
    console.log("ERR CMD");
    return state;
  }
  if (cmd === "INIT") {
    return cmdInit(state, tokens);
  }
  if (!state.initialized) {
    console.log("ERR NOINIT");
    return state;
  }
  if (cmd === "BUILD") {
    mutations.cmdBuild(state, tokens);
  } else if (cmd === "GUEST") {
    mutations.cmdGuest(state, tokens);
  } else if (cmd === "STEP") {
    mutations.cmdStep(state, tokens);
  } else if (cmd === "UNDO") {
    history.cmdUndo(state, tokens);
  } else if (cmd === "REPORT") {
    query.cmdReport(state, tokens);
  } else if (cmd === "RANK") {
    ranking.cmdRank(state, tokens);
  }
  return state;
}

function main() {
  let state = resetState(0);
  state.initialized = false;
  const input = fs.readFileSync(0, "utf8");
  for (const raw of input.split("\n")) {
    const tokens = tokenize(raw);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0] === "QUIT") {
      break;
    }
    try {
      state = dispatch(state, tokens);
    } catch (err) {
      console.log("ERR ARG");
    }
  }
}

main();
