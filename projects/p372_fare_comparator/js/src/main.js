const fs = require("fs");
const parser = require("./parser");
const { Store } = require("./store");
const mutations = require("./mutations");
const { History, parseUndo } = require("./history");
const query = require("./query");
const ranking = require("./ranking");
const analytics = require("./analytics");

function printError(code) {
  console.log("ERR " + code);
}

function handleCompare(store, tokens) {
  if (tokens.length < 2) {
    printError("ARGS");
    return;
  }
  const parsed = parser.splitCompare(tokens);
  if (parsed.error !== null) {
    printError(parsed.error);
    return;
  }
  const result = ranking.compare(store, parsed.tripId, parsed.mode, parsed.limit);
  if (result.error !== null) {
    printError(result.error);
    return;
  }
  console.log("COUNT " + result.rows.length);
  const ranks = ranking.ranksWithTies(result.rows);
  for (let i = 0; i < result.rows.length; i += 1) {
    const row = result.rows[i];
    console.log("RANK " + ranks[i] + " " + row.id + " " + row.mode + " " + row.total);
  }
  const best = ranking.bestRow(result.rows);
  if (best !== null) {
    console.log("BEST " + best.id + " " + best.total);
  }
}

function handleStats(store, tokens) {
  const parsed = query.parseStatsMode(tokens);
  if (parsed.error !== null) {
    printError(parsed.error);
    return;
  }
  const stats = analytics.summarize(store, parsed.mode);
  for (const line of analytics.formatStats(stats)) {
    console.log(line);
  }
}

function handleUndo(store, history, tokens) {
  const parsed = parseUndo(tokens);
  if (parsed.error !== null) {
    printError(parsed.error);
    return;
  }
  const error = history.undo(store, parsed.steps);
  if (error !== null) {
    printError(error);
    return;
  }
  console.log("OK UNDO " + parsed.steps);
}

function dispatch(store, history, tokens) {
  const command = tokens[0].toUpperCase();
  if (command === "ADD") {
    const error = mutations.addPlan(store, history, tokens);
    if (error === null) {
      console.log("OK ADD " + tokens[1]);
    } else {
      printError(error);
    }
  } else if (command === "UPDATE") {
    const error = mutations.updatePlan(store, history, tokens);
    if (error === null) {
      console.log("OK UPDATE " + tokens[1]);
    } else {
      printError(error);
    }
  } else if (command === "DEL") {
    const error = mutations.deletePlan(store, history, tokens);
    if (error === null) {
      console.log("OK DEL " + tokens[1]);
    } else {
      printError(error);
    }
  } else if (command === "TRIP") {
    const error = mutations.addTrip(store, history, tokens);
    if (error === null) {
      console.log("OK TRIP " + tokens[1]);
    } else {
      printError(error);
    }
  } else if (command === "COMPARE") {
    handleCompare(store, tokens);
  } else if (command === "STATS") {
    handleStats(store, tokens);
  } else if (command === "UNDO") {
    handleUndo(store, history, tokens);
  } else {
    printError("UNKNOWN_CMD");
  }
}

function run() {
  const store = new Store();
  const history = new History();
  const input = fs.readFileSync(0, "utf8");
  const lines = input.split(/\r?\n/);
  for (const line of lines) {
    const tokens = parser.tokenize(line);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0].toUpperCase() === "QUIT") {
      break;
    }
    dispatch(store, history, tokens);
  }
}

run();
