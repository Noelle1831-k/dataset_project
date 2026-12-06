"use strict";

const fs = require("fs");
const parser = require("./parser");
const storeModule = require("./store");
const historyModule = require("./history");
const mutations = require("./mutations");
const query = require("./query");
const ranking = require("./ranking");
const analytics = require("./analytics");

const KNOWN = new Set([
  "LAYER", "CROP", "RESIZE", "ROTATE", "ADJUST", "ANNOTATE", "FILTER",
  "UNDO", "SHOW", "QUERY", "RANK", "STATS",
]);

class Emitter {
  constructor() {
    this.lines = [];
  }

  emit(line) {
    this.lines.push(line);
  }

  flush() {
    if (this.lines.length === 0) {
      return;
    }
    process.stdout.write(this.lines.join("\n") + "\n");
  }
}

function cmdShow(store, out, ident) {
  const layer = store.get(ident);
  if (layer === null) {
    return "NOENT";
  }
  out.emit("SHOW " + query.fullFields(layer).join(" "));
  return null;
}

function cmdQuery(store, out, tag, prefix) {
  const rows = query.select(store, tag, prefix);
  out.emit("QUERY " + String(rows.length));
  for (let i = 0; i < rows.length; i += 1) {
    out.emit("row " + query.rowFields(rows[i]).join(" "));
  }
  return null;
}

function cmdRank(store, out, kTok) {
  const k = parser.parseInteger(kTok);
  if (k === null) {
    return "BADARGS";
  }
  const ranked = ranking.topK(store, k);
  out.emit("RANK " + String(ranked.length));
  const rows = ranking.rankRows(ranked);
  for (let i = 0; i < rows.length; i += 1) {
    out.emit("row " + rows[i].join(" "));
  }
  return null;
}

function dispatch(store, history, out, parts) {
  const verb = parts[0];
  if (verb === "SHOW" && parts.length === 2) {
    return cmdShow(store, out, parts[1]);
  }
  if (verb === "QUERY" && parts.length === 3) {
    return cmdQuery(store, out, parts[1], parts[2]);
  }
  if (verb === "RANK" && parts.length === 2) {
    return cmdRank(store, out, parts[1]);
  }
  if (verb === "STATS" && parts.length === 1) {
    out.emit(analytics.statsRow(store));
    return null;
  }
  if (verb === "UNDO" && parts.length === 1) {
    if (!history.undo()) {
      return "EMPTY";
    }
    return null;
  }
  const row3 = parser.splitRow(parts, 3);
  if (verb === "LAYER" && row3.ok) {
    const args = row3.args;
    return historyModule.guardedApply(history, () => mutations.makeLayer(store, args[0], args[1], args[2]));
  }
  const row5 = parser.splitRow(parts, 5);
  if (verb === "CROP" && row5.ok) {
    const args = row5.args;
    return historyModule.guardedApply(history, () => mutations.crop(store, args[0], args[1], args[2], args[3], args[4]));
  }
  if (verb === "RESIZE" && row3.ok) {
    const args = row3.args;
    return historyModule.guardedApply(history, () => mutations.resize(store, args[0], args[1], args[2]));
  }
  if (verb === "ROTATE" && parts.length === 3) {
    const ident = parts[1];
    const deg = parts[2];
    return historyModule.guardedApply(history, () => mutations.rotate(store, ident, deg));
  }
  if (verb === "ADJUST" && parts.length === 4) {
    const ident = parts[1];
    const field = parts[2];
    const delta = parts[3];
    return historyModule.guardedApply(history, () => mutations.adjust(store, ident, field, delta));
  }
  if (verb === "ANNOTATE" && parts.length === 5) {
    const ident = parts[1];
    const tag = parts[2];
    const font = parts[3];
    const shape = parts[4];
    return historyModule.guardedApply(history, () => mutations.annotate(store, ident, tag, font, shape));
  }
  if (verb === "FILTER" && parts.length === 3) {
    const ident = parts[1];
    const kind = parts[2];
    return historyModule.guardedApply(history, () => mutations.applyFilter(store, ident, kind));
  }
  if (KNOWN.has(verb)) {
    return "BADARGS";
  }
  return "UNKNOWN";
}

function run(text) {
  const store = new storeModule.Store();
  const history = new historyModule.History(store);
  const out = new Emitter();
  const lines = text.split("\n");
  for (let i = 0; i < lines.length; i += 1) {
    const parts = parser.tokenize(lines[i]);
    if (parts.length === 0) {
      continue;
    }
    if (parts[0] === "EOF" || parts[0] === "QUIT") {
      if (parts.length === 1) {
        break;
      }
    }
    const err = dispatch(store, history, out, parts);
    if (err !== null) {
      out.emit("ERR " + err);
    }
  }
  out.flush();
  return 0;
}

function main() {
  let data = "";
  try {
    data = fs.readFileSync(0, "utf8");
  } catch (err) {
    data = "";
  }
  return run(data);
}

if (require.main === module) {
  process.exitCode = main();
}

module.exports = { run, dispatch, main };
