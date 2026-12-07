const fs = require("fs");
const analytics = require("./analytics");
const historyModule = require("./history");
const mutations = require("./mutations");
const parser = require("./parser");
const query = require("./query");
const ranking = require("./ranking");
const store = require("./store");

function handlePredict(state, tokens) {
  if (!state.initialized) {
    return "ERR STATE";
  }
  if (tokens.length !== 2 || !parser.validId(tokens[1])) {
    return "ERR ARG";
  }
  const match = query.findMatch(state, tokens[1]);
  if (match === null) {
    return "ERR NOTFOUND";
  }
  const probabilities = ranking.prediction(match);
  const candidates = ranking.buildCandidates(probabilities, match);
  const best = ranking.bestCandidate(candidates);
  return `PREDICT ${match.mid} ${probabilities[0]} ${probabilities[1]} ${probabilities[2]} ${best.out} ${best.odds} ${best.ev}`;
}

function execute(state, hist, tokens) {
  const command = tokens[0].toUpperCase();
  let apply = null;
  if (command === "INIT") {
    apply = mutations.applyInit;
  } else if (command === "MATCH") {
    apply = mutations.applyMatch;
  } else if (command === "BET") {
    apply = mutations.applyBet;
  } else if (command === "SETTLE") {
    apply = mutations.applySettle;
  }
  if (apply === null) {
    return { state, message: null };
  }
  const snapshot = store.cloneState(state);
  const result = apply(state, tokens);
  if (result.ok) {
    hist.push(command, snapshot);
  }
  return { state, message: result.message };
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  const lines = input.split(/\r?\n/);
  let state = store.newState();
  const hist = new historyModule.History();
  for (const line of lines) {
    const tokens = parser.splitLine(line);
    if (tokens.length === 0) {
      continue;
    }
    const command = tokens[0].toUpperCase();
    if (command === "QUIT") {
      if (tokens.length === 1) {
        break;
      }
      console.log("ERR SYNTAX");
      continue;
    }
    if (command === "INIT" || command === "MATCH" || command === "BET" || command === "SETTLE") {
      const result = execute(state, hist, tokens);
      state = result.state;
      console.log(result.message);
      continue;
    }
    if (command === "UNDO") {
      if (tokens.length !== 1) {
        console.log("ERR SYNTAX");
        continue;
      }
      const entry = hist.pop();
      if (entry === null) {
        console.log("ERR NO_UNDO");
        continue;
      }
      state = entry.snapshot;
      const tail = state.initialized ? String(state.bankroll) : "UNINIT";
      console.log(`OK UNDO ${entry.label} ${tail}`);
      continue;
    }
    if (command === "PREDICT") {
      console.log(handlePredict(state, tokens));
      continue;
    }
    if (command === "STATS") {
      if (tokens.length !== 1) {
        console.log("ERR SYNTAX");
      } else if (!state.initialized) {
        console.log("ERR STATE");
      } else {
        console.log(analytics.summarize(state));
      }
      continue;
    }
    console.log("ERR UNKNOWN");
  }
  return 0;
}

process.exitCode = main();
