const fs = require("fs");
const parser = require("./parser");
const store = require("./store");
const mutations = require("./mutations");
const history = require("./history");
const query = require("./query");
const ranking = require("./ranking");
const analytics = require("./analytics");

function err(code) {
  console.log("ERR " + code);
}

function cmdNew(app, args) {
  if (args.length !== 2) {
    err("SYNTAX");
    return;
  }
  const cap = parser.parseCap(args[1]);
  if (!parser.validName(args[0]) || cap === null) {
    err("ARG");
    return;
  }
  mutations.doNew(app, args[0], cap);
}

function cmdAdd(app, args) {
  if (args.length !== 2) {
    err("SYNTAX");
    return;
  }
  const value = parser.parseValue(args[1]);
  if (value === null) {
    err("ARG");
    return;
  }
  mutations.doAdd(app, args[0], value);
}

function cmdDel(app, args) {
  if (args.length !== 2) {
    err("SYNTAX");
    return;
  }
  const value = parser.parseValue(args[1]);
  if (value === null) {
    err("ARG");
    return;
  }
  mutations.doDel(app, args[0], value);
}

function cmdSet(app, args) {
  if (args.length !== 3) {
    err("SYNTAX");
    return;
  }
  const slot = parser.parseIntToken(args[1]);
  const value = parser.parseValue(args[2]);
  if (slot === null || value === null) {
    err("ARG");
    return;
  }
  mutations.doSet(app, args[0], slot, value);
}

function cmdFreq(app, args) {
  if (args.length !== 1 && args.length !== 3) {
    err("SYNTAX");
    return;
  }
  const index = store.findDs(app, args[0]);
  if (index < 0) {
    err("NOENT");
    return;
  }
  let low = null;
  let high = null;
  if (args.length === 3) {
    low = parser.parseIntToken(args[1]);
    high = parser.parseIntToken(args[2]);
    if (low === null || high === null) {
      err("ARG");
      return;
    }
    if (low > high) {
      err("RANGE");
      return;
    }
  }
  const result = query.freqTable(app.sets[index], low, high);
  console.log("FREQ " + args[0] + " " + result.table.length + " " + result.matched);
  for (let i = 0; i < result.table.length; i += 1) {
    const row = result.table[i];
    console.log("v " + row[0] + " c " + row[1]);
  }
}

function cmdTop(app, args) {
  if (args.length !== 2) {
    err("SYNTAX");
    return;
  }
  const count = parser.parsePositive(args[1]);
  if (count === null) {
    err("ARG");
    return;
  }
  const index = store.findDs(app, args[0]);
  if (index < 0) {
    err("NOENT");
    return;
  }
  ranking.printTop(app.sets[index], args[0], count);
}

function cmdStats(app, args) {
  if (args.length !== 1) {
    err("SYNTAX");
    return;
  }
  const index = store.findDs(app, args[0]);
  if (index < 0) {
    err("NOENT");
    return;
  }
  const ds = app.sets[index];
  if (ds.values.length === 0) {
    err("EMPTY");
    return;
  }
  analytics.printStats(ds, args[0]);
}

function cmdUndo(app, args) {
  if (args.length > 1) {
    err("SYNTAX");
    return;
  }
  let count = 1;
  if (args.length === 1) {
    count = parser.parsePositive(args[0]);
    if (count === null) {
      err("ARG");
      return;
    }
  }
  const applied = history.undoMany(app, count);
  if (applied < 0) {
    err("UNDO");
    return;
  }
  console.log("OK UNDO " + applied + " " + app.hist.length);
}

function runLine(app, line) {
  const tokens = parser.splitWs(line);
  if (tokens.length === 0) {
    return true;
  }
  const cmd = tokens[0];
  const args = tokens.slice(1);
  if (cmd === "QUIT") {
    if (args.length !== 0) {
      err("SYNTAX");
      return true;
    }
    return false;
  }
  if (cmd === "NEW") {
    cmdNew(app, args);
  } else if (cmd === "ADD") {
    cmdAdd(app, args);
  } else if (cmd === "DEL") {
    cmdDel(app, args);
  } else if (cmd === "SET") {
    cmdSet(app, args);
  } else if (cmd === "FREQ") {
    cmdFreq(app, args);
  } else if (cmd === "TOP") {
    cmdTop(app, args);
  } else if (cmd === "STATS") {
    cmdStats(app, args);
  } else if (cmd === "UNDO") {
    cmdUndo(app, args);
  } else {
    err("CMD");
  }
  return true;
}

function main() {
  const app = new store.App();
  const data = fs.readFileSync(0, "utf8");
  const lines = data.split("\n");
  for (let i = 0; i < lines.length; i += 1) {
    const line = lines[i].trim();
    if (line === "") {
      continue;
    }
    try {
      if (!runLine(app, line)) {
        break;
      }
    } catch (error) {
      err("SYNTAX");
    }
  }
}

main();
