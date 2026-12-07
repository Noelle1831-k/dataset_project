"use strict";

const fs = require("fs");
const lexer = require("./lexer");
const domain = require("./domain");
const registryModule = require("./registry");
const opsModule = require("./ops");
const journalModule = require("./journal");
const searchModule = require("./search");
const metrics = require("./metrics");

const store = registryModule.createRegistry();
const engine = opsModule.createEngine(store);
const journal = journalModule.createJournal();
const search = searchModule.createSearch(store);
const output = [];

function error(code) {
  output.push(`ERR ${code}`);
}

function mutate(command, args) {
  const before = store.snapshot();
  let result;
  if (command === "REGISTER") result = engine.register(args);
  else if (command === "UPDATE") result = engine.update(args);
  else if (command === "REMOVE") result = engine.remove(args);
  else result = engine.convert(args);
  if (result.code) {
    error(result.code);
    return;
  }
  journal.capture(before);
  if (command === "REGISTER") output.push(`OK REGISTER id=${result.data.id}`);
  else if (command === "UPDATE") {
    output.push(`OK UPDATE id=${result.data.id} changes=${result.data.changes}`);
  } else if (command === "REMOVE") output.push(`OK REMOVE id=${result.data.id}`);
  else {
    output.push(`OK CONVERT id=${result.data.id} score=${result.data.score} status=converted`);
  }
}

function handle(command, args) {
  if (command === "REGISTER" || command === "UPDATE" ||
      command === "REMOVE" || command === "CONVERT") {
    mutate(command, args);
    return true;
  }
  if (command === "ROLLBACK") {
    if (args.length > 1) error("BAD_SYNTAX");
    else if (args.length === 1 && lexer.decodeInt(args[0], 1, 50) === null) error("BAD_ARG");
    else if (journal.depth() === 0) error("EMPTY");
    else {
      const steps = args.length ? lexer.decodeInt(args[0], 1, 50) : 1;
      if (!journal.rollback(store, steps)) error("BAD_ARG");
      else output.push(`OK ROLLBACK steps=${steps} records=${store.count()}`);
    }
  } else if (command === "FILTER") {
    const result = search.run(args);
    if (result.code) error(result.code);
    else {
      result.records.forEach((record) => output.push(metrics.renderRecord(record)));
      output.push(`OK FILTER n=${result.count}`);
    }
  } else if (command === "REPORT") {
    if (args.length) error("BAD_SYNTAX");
    else output.push(metrics.renderMetrics(store, journal.depth()));
  } else if (command === "INSPECT") {
    if (args.length !== 1) error("BAD_SYNTAX");
    else {
      const id = lexer.decodeId(args[0]);
      const record = id === null ? undefined : store.get(id);
      if (record === undefined) error("NOT_FOUND");
      else output.push(metrics.renderRecord(record).replace("REC ", "ITEM "));
    }
  } else error("BAD_SYNTAX");
  return true;
}

const input = fs.readFileSync(0, "utf8");
const lines = input.split(/\r?\n/);
for (const line of lines) {
  const parsed = lexer.parseCommand(line);
  if (parsed.command === null) continue;
  if (parsed.command === "EXIT" || parsed.command === "QUIT") {
    if (parsed.args.length) {
      error("BAD_SYNTAX");
      continue;
    }
    break;
  }
  handle(parsed.command, parsed.args);
}
if (output.length) process.stdout.write(output.join("\n") + "\n");
