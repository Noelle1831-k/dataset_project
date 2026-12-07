"use strict";

const fs = require("fs");
const { MAX_RECORDS, parseBudget, parseFrames, parseId, parseInteger } = require("./parser");
const { parseScore, parseSport, tokenize, validAthlete } = require("./parser");
const { History } = require("./history");
const { addRecord, deleteRecord, updateRecord } = require("./mutations");
const { formatListing, scanRange } = require("./query");
const { formatRanking, topK } = require("./ranking");
const { Store } = require("./store");
const { formatDrill, formatStats, planDrill, summarize } = require("./analytics");

const ERR_ARGS = "ERR ARGS";

function handleAdd(tokens, store, history) {
  if (tokens.length !== 6) {
    return ERR_ARGS;
  }
  const id = parseId(tokens[1]);
  if (id.code !== "") {
    return "ERR " + id.code;
  }
  if (!validAthlete(tokens[2])) {
    return ERR_ARGS;
  }
  const sport = parseSport(tokens[3]);
  if (sport.code !== "") {
    return "ERR " + sport.code;
  }
  const score = parseScore(tokens[4]);
  if (score.code !== "") {
    return "ERR " + score.code;
  }
  const frames = parseFrames(tokens[5]);
  if (frames.code !== "") {
    return "ERR " + frames.code;
  }
  return addRecord(store, history, id.value, tokens[2], sport.value, score.value, frames.value);
}

function handleUpdate(tokens, store, history) {
  if (tokens.length !== 4) {
    return ERR_ARGS;
  }
  const id = parseId(tokens[1]);
  if (id.code !== "") {
    return "ERR " + id.code;
  }
  const score = parseScore(tokens[2]);
  if (score.code !== "") {
    return "ERR " + score.code;
  }
  const frames = parseFrames(tokens[3]);
  if (frames.code !== "") {
    return "ERR " + frames.code;
  }
  return updateRecord(store, history, id.value, score.value, frames.value);
}

function handleDel(tokens, store, history) {
  if (tokens.length !== 2) {
    return ERR_ARGS;
  }
  const id = parseId(tokens[1]);
  if (id.code !== "") {
    return "ERR " + id.code;
  }
  return deleteRecord(store, history, id.value);
}

function handleQuery(tokens, store) {
  if (tokens.length !== 4) {
    return [ERR_ARGS];
  }
  const sport = parseSport(tokens[1]);
  if (sport.code !== "") {
    return ["ERR " + sport.code];
  }
  const lo = parseScore(tokens[2]);
  if (lo.code !== "") {
    return ["ERR " + lo.code];
  }
  const hi = parseScore(tokens[3]);
  if (hi.code !== "") {
    return ["ERR " + hi.code];
  }
  if (lo.value > hi.value) {
    return ["ERR RANGE"];
  }
  return formatListing(scanRange(store, sport.value, lo.value, hi.value));
}

function handleRank(tokens, store) {
  if (tokens.length < 2 || tokens.length > 3) {
    return [ERR_ARGS];
  }
  const parsed = parseInteger(tokens[1]);
  if (!parsed.ok) {
    return ["ERR SYNTAX"];
  }
  if (parsed.value < 1 || parsed.value > MAX_RECORDS) {
    return ["ERR RANGE"];
  }
  let sport = null;
  if (tokens.length === 3) {
    const parsedSport = parseSport(tokens[2]);
    if (parsedSport.code !== "") {
      return ["ERR " + parsedSport.code];
    }
    sport = parsedSport.value;
  }
  return formatRanking(topK(store, parsed.value, sport));
}

function handleStats(tokens, store) {
  if (tokens.length > 2) {
    return [ERR_ARGS];
  }
  if (tokens.length === 2) {
    const sport = parseSport(tokens[1]);
    if (sport.code !== "") {
      return ["ERR " + sport.code];
    }
    return [formatStats(summarize(store.bySport(sport.value)))];
  }
  return [formatStats(summarize(store.allRecords()))];
}

function handleDrill(tokens, store) {
  if (tokens.length !== 3) {
    return [ERR_ARGS];
  }
  const sport = parseSport(tokens[1]);
  if (sport.code !== "") {
    return ["ERR " + sport.code];
  }
  const budget = parseBudget(tokens[2]);
  if (budget.code !== "") {
    return ["ERR " + budget.code];
  }
  const plan = planDrill(store.bySport(sport.value), budget.value);
  return [formatDrill(plan.value, plan.chosen)];
}

function handle(tokens, store, history) {
  const cmd = tokens[0].toUpperCase();
  if (cmd === "ADD") {
    return [handleAdd(tokens, store, history)];
  }
  if (cmd === "UPDATE") {
    return [handleUpdate(tokens, store, history)];
  }
  if (cmd === "DEL") {
    return [handleDel(tokens, store, history)];
  }
  if (cmd === "UNDO") {
    if (tokens.length !== 1) {
      return [ERR_ARGS];
    }
    return [history.undo(store)];
  }
  if (cmd === "QUERY") {
    return handleQuery(tokens, store);
  }
  if (cmd === "RANK") {
    return handleRank(tokens, store);
  }
  if (cmd === "STATS") {
    return handleStats(tokens, store);
  }
  if (cmd === "DRILL") {
    return handleDrill(tokens, store);
  }
  return ["ERR UNKNOWN_CMD"];
}

function run(text, store, history) {
  const lines = [];
  const rows = text.split("\n");
  for (const row of rows) {
    const tokens = tokenize(row);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0].toUpperCase() === "QUIT") {
      break;
    }
    for (const line of handle(tokens, store, history)) {
      lines.push(line);
    }
  }
  return lines;
}

function main() {
  const text = fs.readFileSync(0, "utf8");
  const store = new Store();
  const history = new History();
  const lines = run(text, store, history);
  if (lines.length > 0) {
    process.stdout.write(lines.join("\n") + "\n");
  }
  return 0;
}

main();
