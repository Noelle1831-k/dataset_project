// Command router and stdin->stdout execution loop.
const fs = require("fs");
const { tokenize, parseInteger } = require("./parser");
const { Store } = require("./store");
const mutations = require("./mutations");
const history = require("./history");
const query = require("./query");
const ranking = require("./ranking");
const analytics = require("./analytics");

const MAX_BATCH = 64;

function dispatch(store, toks) {
  const verb = toks[0];
  const args = toks.slice(1);
  if (verb === "STUDY") {
    return mutations.cmdStudy(store, args);
  }
  if (verb === "LESION") {
    return mutations.cmdLesion(store, args);
  }
  if (verb === "MEASURE") {
    return mutations.cmdMeasure(store, args);
  }
  if (verb === "UPDATE") {
    return mutations.cmdUpdate(store, args);
  }
  if (verb === "DELETE") {
    return mutations.cmdDelete(store, args);
  }
  if (verb === "UNDO") {
    return history.cmdUndo(store, args);
  }
  if (verb === "QUERY") {
    return query.cmdQuery(store, args);
  }
  if (verb === "RANK") {
    return ranking.cmdRank(store, args);
  }
  if (verb === "STATS") {
    if (args.length > 0) {
      return "ERR ARG";
    }
    return analytics.cmdStats(store);
  }
  if (verb === "REPORT") {
    return analytics.cmdReport(store, args);
  }
  if (verb === "RESET") {
    if (args.length > 0) {
      return "ERR ARG";
    }
    store.reset();
    return "RESET";
  }
  return "ERR SYNTAX";
}

function runBatch(store, k, cursor) {
  const outs = [];
  const markValue = history.depth(store);
  let failed = false;
  let applied = 0;
  while (applied < k) {
    if (cursor.pos >= cursor.lines.length) {
      outs.push("ERR ARG");
      failed = true;
      break;
    }
    const line = cursor.lines[cursor.pos];
    cursor.pos += 1;
    const toks = tokenize(line);
    if (toks.length === 0) {
      continue;
    }
    applied += 1;
    const result = dispatch(store, toks);
    outs.push(result);
    if (result.startsWith("ERR")) {
      failed = true;
    }
  }
  if (failed) {
    history.rollbackTo(store, markValue);
    outs.push("BATCH ROLLBACK");
  }
  return outs.join("\n");
}

function main() {
  const raw = fs.readFileSync(0, "utf8");
  const lines = raw.split("\n");
  const cursor = { lines: lines, pos: 0 };
  const store = new Store();
  while (cursor.pos < lines.length) {
    const line = lines[cursor.pos];
    cursor.pos += 1;
    const toks = tokenize(line);
    if (toks.length === 0) {
      continue;
    }
    if (toks[0] === "QUIT") {
      break;
    }
    if (toks[0] === "BATCH") {
      if (toks.length !== 2) {
        console.log("ERR ARG");
        continue;
      }
      const k = parseInteger(toks[1]);
      if (k === null || k < 1 || k > MAX_BATCH) {
        console.log("ERR OVERFLOW");
        continue;
      }
      const text = runBatch(store, k, cursor);
      if (text !== "") {
        console.log(text);
      }
      continue;
    }
    console.log(dispatch(store, toks));
  }
  return 0;
}

process.exit(main());
