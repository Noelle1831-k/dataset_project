"use strict";

const fs = require("fs");
const journal = require("./journal");
const lexer = require("./lexer");
const metrics = require("./metrics");
const ops = require("./ops");
const registry = require("./registry");
const search = require("./search");

function rollback(store, log, values) {
  lexer.rejectUnknown(values, new Set(["steps"]));
  const steps = lexer.parseInteger(values, "steps", 1, 1000, undefined, true);
  if (!log.canRollback(steps)) throw lexer.makeError("E_ROLLBACK", "not enough journal entries");
  let revision = store.getRevision();
  for (let count = 0; count < steps; count += 1) {
    const entry = log.pop();
    if (entry.kind === "create") store.removeAny(entry.rid);
    else store.put(entry.before);
    revision = entry.revisionBefore;
  }
  store.setRevision(revision);
  return ["OK ROLLBACK steps=" + steps + " rev=" + revision];
}

function dispatch(line, store, log, engine) {
  const parsed = lexer.tokenize(line);
  const verb = parsed.verb;
  const values = parsed.values;
  if (verb === "EXIT" || verb === "QUIT") {
    if (Object.keys(values).length > 0) throw lexer.makeError("E_SYNTAX", "exit takes no arguments");
    return null;
  }
  if (verb === "CREATE") return engine.create(values);
  if (verb === "UPDATE") return engine.update(values);
  if (verb === "REMOVE") return engine.remove(values);
  if (verb === "GENERATE") return engine.generate(values);
  if (verb === "FILTER") return metrics.renderFilter(search.filterRecipes(store, values));
  if (verb === "RANK") {
    lexer.rejectUnknown(values, new Set(["limit"]));
    const limit = lexer.parseInteger(values, "limit", 1, 20, undefined, true);
    const ordered = search.rankRecipes(store, limit);
    return metrics.renderRank(ordered, store.size());
  }
  if (verb === "ROLLBACK") return rollback(store, log, values);
  throw lexer.makeError("E_CMD", "unknown command " + verb);
}

function main() {
  const data = fs.readFileSync(0, "utf8");
  const store = registry.createRegistry();
  const log = journal.createJournal();
  const engine = ops.createEngine(store, log);
  const lines = data.split(/\r?\n/);
  for (let index = 0; index < lines.length; index += 1) {
    const line = lines[index].trim();
    if (line === "") continue;
    try {
      const result = dispatch(line, store, log, engine);
      if (result === null) break;
      for (const output of result) process.stdout.write(output + "\n");
    } catch (error) {
      if (error && typeof error.code === "string" && error.code.startsWith("E_")) {
        process.stdout.write("ERR " + error.code + "\n");
      } else {
        process.stdout.write("ERR E_STATE\n");
      }
    }
  }
}

main();
