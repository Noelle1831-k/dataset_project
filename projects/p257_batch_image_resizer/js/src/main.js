const fs = require("fs");
const analytics = require("./analytics");
const history = require("./history");
const mutations = require("./mutations");
const query = require("./query");
const ranking = require("./ranking");
const store = require("./store");
const {
  CliError, parseInteger, parseId, parseDimension, parseFormat,
  parseMode, parseAlgo, parseCommand,
} = require("./parser");

function parseArguments(command, raw) {
  if (command === "ADD") {
    return [
      parseId(raw[0]), parseFormat(raw[1]), parseDimension(raw[2]),
      parseDimension(raw[3]), parseDimension(raw[4]), parseDimension(raw[5]),
    ];
  }
  if (command === "SET") {
    return [parseId(raw[0]), parseMode(raw[1]), parseAlgo(raw[2])];
  }
  if (command === "RESIZE" || command === "DEL") {
    return [parseId(raw[0])];
  }
  if (command === "RANK") {
    return [parseInteger(raw[0])];
  }
  if (command === "LIST") {
    return [raw.length > 0 ? raw[0] : null];
  }
  return [];
}

function emitMutation(state, command, args) {
  const saved = history.snapshot(state);
  const result = mutations.applyMutation(state, command, args);
  history.record(state, command, saved);
  if (command === "ADD") {
    console.log("OK ADD " + result[1] + " " + result[2] + " " + result[3]);
  } else if (command === "SET") {
    console.log("OK SET " + result[1] + " " + result[2] + " " +
      result[3] + " " + result[4] + " " + result[5]);
  } else if (command === "RESIZE") {
    console.log("OK RESIZE " + result[1] + " " + result[2] + " " +
      result[3] + " " + result[4] + " " + result[5]);
  } else {
    console.log("OK DEL " + result[1]);
  }
}

function execute(state, command, raw) {
  if (["ADD", "SET", "RESIZE", "DEL"].includes(command)) {
    emitMutation(state, command, parseArguments(command, raw));
    return;
  }
  if (command === "UNDO") {
    console.log("OK UNDO " + history.undo(state));
    return;
  }
  if (command === "LIST") {
    const args = parseArguments(command, raw);
    for (const line of query.listLines(state, args[0])) {
      console.log(line);
    }
    return;
  }
  if (command === "RANK") {
    const args = parseArguments(command, raw);
    for (const line of ranking.rankImages(state, args[0])) {
      console.log(line);
    }
    return;
  }
  if (command === "STATS") {
    console.log(analytics.statsLine(state));
  }
}

function main() {
  const state = store.createState();
  const input = fs.readFileSync(0, "utf8");
  for (const line of input.split(/\r?\n/)) {
    try {
      const parsed = parseCommand(line);
      if (parsed === null) {
        continue;
      }
      if (parsed.command === "QUIT") {
        break;
      }
      execute(state, parsed.command, parsed.args);
    } catch (error) {
      if (error instanceof CliError) {
        console.log("ERR " + error.code);
      } else {
        throw error;
      }
    }
  }
}

main();
