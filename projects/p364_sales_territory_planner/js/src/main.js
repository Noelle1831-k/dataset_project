"use strict";

const fs = require("fs");
const analytics = require("./analytics");
const mutations = require("./mutations");
const query = require("./query");
const ranking = require("./ranking");
const { History } = require("./history");
const { InputError, decodeCommand } = require("./parser");
const { Store } = require("./store");

function execute(store, history, command, args) {
  if (command === "ADD") {
    return [mutations.add(store, history, args)];
  }
  if (command === "ASSIGN") {
    return [mutations.assign(store, history, args)];
  }
  if (command === "UPDATE") {
    return [mutations.update(store, history, args)];
  }
  if (command === "RECORD") {
    return [mutations.record(store, history, args)];
  }
  if (command === "DELETE") {
    return [mutations.remove(store, history, args)];
  }
  if (command === "UNDO") {
    if (args.length !== 0) {
      throw new InputError("SYNTAX");
    }
    return [mutations.undo(store, history)];
  }
  if (command === "LIST") {
    const rows = query.listQuery(store, args);
    return rows.concat(["END LIST " + String(rows.length)]);
  }
  if (command === "RANK") {
    const rows = ranking.rankQuery(store, args);
    return rows.concat(["END RANK " + String(rows.length)]);
  }
  if (command === "STATS") {
    if (args.length !== 0) {
      throw new InputError("SYNTAX");
    }
    return analytics.statsLines(store);
  }
  throw new InputError("SYNTAX");
}

function run(lines) {
  const store = new Store();
  const history = new History();
  const output = [];
  for (const raw of lines) {
    let decoded;
    try {
      decoded = decodeCommand(raw);
    } catch (error) {
      if (error instanceof InputError) {
        output.push("ERR " + error.code);
        continue;
      }
      throw error;
    }
    if (decoded === null) {
      continue;
    }
    if (decoded.command === "QUIT") {
      break;
    }
    try {
      output.push(...execute(store, history, decoded.command, decoded.args));
    } catch (error) {
      if (error instanceof InputError) {
        output.push("ERR " + error.code);
      } else {
        throw error;
      }
    }
  }
  return output;
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  const lines = input.split(/\r?\n/);
  const output = run(lines);
  if (output.length > 0) {
    process.stdout.write(output.join("\n") + "\n");
  }
}

module.exports = { execute, run, main };

if (require.main === module) {
  main();
}
