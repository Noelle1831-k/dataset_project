"use strict";

const fs = require("fs");

const { isBlank, tokenize, parseIntCode } = require("./parser");
const { State } = require("./store");
const { History } = require("./history");
const { doInit, doBuild, doRecruit, doRaid, doTick } = require("./mutations");
const { select, buildRow, parseFilter } = require("./query");
const { render } = require("./ranking");
const { summarize } = require("./analytics");

const JOURNALED = ["BUILD", "RECRUIT", "RAID", "TICK"];

function report(state, args) {
  if (args.length === 0) {
    return "ERR SUBCOMMAND";
  }
  const sub = args[0];
  const rest = args.slice(1);
  if (sub === "STATE") {
    if (rest.length !== 0) {
      return "ERR ARGS";
    }
    return "STATE " + state.turn + " " + state.gold + " " + state.food + " " +
      state.wood + " " + state.stone + " " + state.army + " " + state.count() +
      " " + state.wins + " " + state.territories + " " + state.prestige();
  }
  if (sub === "TOP") {
    if (rest.length !== 1) {
      return "ERR ARGS";
    }
    const parsed = parseIntCode(rest[0], 1, 256);
    if (parsed.code !== "") {
      return parsed.code;
    }
    return render(state, parsed.value);
  }
  if (sub === "QUERY") {
    const filter = parseFilter(rest);
    if (filter.code !== "") {
      return filter.code;
    }
    const rows = select(state, filter.kind, filter.floor);
    const lines = [];
    for (let index = 0; index < rows.length; index += 1) {
      lines.push(buildRow(rows[index], state.turn));
    }
    lines.push("COUNT " + rows.length);
    return lines.join("\n");
  }
  if (sub === "STATS") {
    if (rest.length !== 0) {
      return "ERR ARGS";
    }
    return summarize(state);
  }
  return "ERR SUBCOMMAND";
}

function handle(state, journal, tokens) {
  const verb = tokens[0];
  const args = tokens.slice(1);
  if (verb === "INIT") {
    journal.clear();
    return doInit(state, args);
  }
  if (!state.initialized) {
    return "ERR NO_INIT";
  }
  if (JOURNALED.indexOf(verb) >= 0) {
    journal.push(state);
    if (verb === "BUILD") {
      return doBuild(state, args);
    }
    if (verb === "RECRUIT") {
      return doRecruit(state, args);
    }
    if (verb === "RAID") {
      return doRaid(state, args);
    }
    return doTick(state, args);
  }
  if (verb === "UNDO") {
    if (args.length !== 0) {
      return "ERR ARGS";
    }
    if (!journal.undo(state)) {
      return "ERR NO_HISTORY";
    }
    return "OK UNDO " + state.turn;
  }
  if (verb === "REPORT") {
    return report(state, args);
  }
  return "ERR UNKNOWN_COMMAND";
}

function run(text) {
  const state = new State();
  const journal = new History();
  const source = text.replace(/\r\n/g, "\n");
  const lines = source.split("\n");
  const output = [];
  for (let index = 0; index < lines.length; index += 1) {
    const raw = lines[index];
    if (isBlank(raw)) {
      continue;
    }
    const tokens = tokenize(raw);
    if (tokens[0] === "QUIT") {
      break;
    }
    output.push(handle(state, journal, tokens));
  }
  if (output.length > 0) {
    process.stdout.write(output.join("\n") + "\n");
  }
  return 0;
}

function main() {
  let text = "";
  try {
    text = fs.readFileSync(0, "utf8");
  } catch (error) {
    text = "";
  }
  return run(text);
}

if (require.main === module) {
  main();
}

module.exports = { report, handle, run, main };
