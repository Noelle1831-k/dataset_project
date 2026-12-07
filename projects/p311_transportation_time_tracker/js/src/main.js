const fs = require("fs");
const parser = require("./parser");
const store = require("./store");
const history = require("./history");
const mutations = require("./mutations");
const query = require("./query");
const ranking = require("./ranking");
const analytics = require("./analytics");

function handleRank(data, toks) {
  if (toks.length !== 3) {
    return "ERR ARGS";
  }
  let res = parser.modeOrAll(toks[1]);
  if (res[0] !== null) {
    return "ERR " + res[0];
  }
  const mode = res[1];
  res = parser.parseInt10(toks[2], 0, 1000);
  if (res[0] !== null) {
    return "ERR " + res[0];
  }
  const picked = query.select(data.allRecords(), mode);
  return ranking.formatRank(ranking.rank(picked, res[1]));
}

function handleStats(data, toks) {
  if (toks.length !== 2) {
    return "ERR ARGS";
  }
  const res = parser.modeOrAll(toks[1]);
  if (res[0] !== null) {
    return "ERR " + res[0];
  }
  const picked = query.select(data.allRecords(), res[1]);
  return analytics.formatStats(picked);
}

function dispatch(toks, data, hist) {
  const cmd = parser.cmdWord(toks[0]);
  if (cmd === "ADD") {
    return mutations.handleAdd(data, hist, toks);
  }
  if (cmd === "UPD") {
    return mutations.handleUpd(data, hist, toks);
  }
  if (cmd === "DEL") {
    return mutations.handleDel(data, hist, toks);
  }
  if (cmd === "DONE") {
    return mutations.handleDone(data, hist, toks);
  }
  if (cmd === "UNDO") {
    if (toks.length !== 1) {
      return "ERR ARGS";
    }
    const res = hist.undo(data);
    if (!res[0]) {
      return "ERR EMPTY";
    }
    return "OK " + res[1];
  }
  if (cmd === "RANK") {
    return handleRank(data, toks);
  }
  if (cmd === "STATS") {
    return handleStats(data, toks);
  }
  return "ERR CMD";
}

function run(text) {
  const data = new store.Store();
  const hist = new history.History();
  const lines = [];
  const rows = text.split("\n");
  for (let i = 0; i < rows.length; i += 1) {
    const toks = parser.tokenize(rows[i]);
    if (toks.length === 0) {
      continue;
    }
    const word = parser.cmdWord(toks[0]);
    if (word === "QUIT" && toks.length === 1) {
      break;
    }
    lines.push(dispatch(toks, data, hist));
  }
  return lines.join("\n");
}

function main() {
  const text = fs.readFileSync(0, "utf8");
  const result = run(text);
  if (result.length > 0) {
    process.stdout.write(result + "\n");
  }
}

main();
