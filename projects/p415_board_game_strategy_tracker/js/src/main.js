const fs = require("fs");

const { doStats } = require("./analytics");
const { History, doUndo } = require("./history");
const { doAdd, doDel, doInit, doUpd } = require("./mutations");
const { err, splitFields, upper } = require("./parser");
const { doQuery } = require("./query");
const { doTop } = require("./ranking");
const { Store } = require("./store");

function dispatch(store, hist, fields) {
  const cmd = upper(fields[0]);
  if (cmd === "INIT") {
    return [doInit(store, fields)];
  }
  if (!store.active) {
    return [err("NO_SESSION")];
  }
  if (cmd === "ADD") {
    return [doAdd(store, hist, fields)];
  }
  if (cmd === "UPD") {
    return [doUpd(store, hist, fields)];
  }
  if (cmd === "DEL") {
    return [doDel(store, hist, fields)];
  }
  if (cmd === "UNDO") {
    return [doUndo(store, hist, fields)];
  }
  if (cmd === "QUERY") {
    return doQuery(store, fields);
  }
  if (cmd === "TOP") {
    return doTop(store, fields);
  }
  if (cmd === "STATS") {
    if (fields.length !== 1) {
      return [err("SYNTAX")];
    }
    return doStats(store);
  }
  return [err("SYNTAX")];
}

function run() {
  const input = fs.readFileSync(0, "utf8");
  const lines = input.split("\n");
  const store = new Store();
  const hist = new History();
  for (let i = 0; i < lines.length; i += 1) {
    const fields = splitFields(lines[i]);
    if (fields.length === 0) {
      continue;
    }
    if (upper(fields[0]) === "QUIT") {
      break;
    }
    const out = dispatch(store, hist, fields);
    for (const line of out) {
      console.log(line);
    }
  }
  return 0;
}

run();
