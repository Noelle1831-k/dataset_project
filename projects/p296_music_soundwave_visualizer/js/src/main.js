"use strict";

const fs = require("fs");

const { showLines, statsLine } = require("./analytics");
const { initHistory, undo } = require("./history");
const { opDef, opDrop, opPush, opView } = require("./mutations");
const { inRange, parseInteger, tokenize } = require("./parser");
const { topK, trackSummary } = require("./ranking");
const { initStore } = require("./store");

function dispatch(store, hist, tokens) {
  const command = tokens[0].toUpperCase();
  const args = tokens.slice(1);
  if (command === "DEF") {
    return [opDef(store, hist, args)];
  }
  if (command === "PUSH") {
    return [opPush(store, hist, args)];
  }
  if (command === "VIEW") {
    return [opView(store, hist, args)];
  }
  if (command === "DROP") {
    return [opDrop(store, hist, args)];
  }
  if (command === "SHOW") {
    if (args.length !== 1) {
      return ["ERR SYNTAX"];
    }
    const track = store.tracks.get(args[0]);
    if (track === undefined) {
      return ["ERR NOT_FOUND"];
    }
    return showLines(track);
  }
  if (command === "TOP") {
    if (args.length !== 1) {
      return ["ERR SYNTAX"];
    }
    const k = parseInteger(args[0]);
    if (!inRange(k, 1, 1000)) {
      return ["ERR RANGE"];
    }
    const rows = topK(store, k);
    const lines = ["TOP " + rows.length];
    for (const row of rows) {
      const summary = trackSummary(row.track);
      lines.push(
        row.rank +
          " " +
          row.track.id +
          " " +
          row.track.title +
          " energy=" +
          summary.energy +
          " peak=" +
          summary.peak +
          " rms=" +
          summary.rms
      );
    }
    return lines;
  }
  if (command === "STATS") {
    if (args.length !== 0) {
      return ["ERR SYNTAX"];
    }
    return [statsLine(store)];
  }
  if (command === "UNDO") {
    if (args.length !== 0) {
      return ["ERR SYNTAX"];
    }
    return [undo(store, hist)];
  }
  return ["ERR UNKNOWN_CMD"];
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  const store = initStore();
  const hist = initHistory();
  const lines = input.split(/\r?\n/);
  for (const line of lines) {
    const tokens = tokenize(line);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0].toUpperCase() === "QUIT") {
      break;
    }
    const output = dispatch(store, hist, tokens);
    if (output.length > 0) {
      process.stdout.write(output.join("\n") + "\n");
    }
  }
  return 0;
}

if (require.main === module) {
  main();
}

module.exports = {
  dispatch,
  main,
};
