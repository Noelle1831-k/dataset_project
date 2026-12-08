"use strict";

const fs = require("fs");
const { DomainError, ERR } = require("./domain");
const { decodeInt, parseLine } = require("./lexer");
const { createJournal } = require("./journal");
const { createEngine } = require("./ops");
const metrics = require("./metrics");

function mutate(engine, journal, action, values) {
  if (!journal.canRecord()) throw new DomainError(ERR.LIMIT);
  let ident;
  let extra = "";
  if (action === "ADD") {
    ident = engine.add(values).ident;
  } else if (action === "UPDATE") {
    ident = engine.update(values).ident;
  } else {
    const removed = engine.remove(values);
    ident = removed.task.ident;
    extra = ` detached=${removed.detached}`;
  }
  const version = journal.record(engine.registry.allTasks());
  return `OK ${action} id=${ident}${extra} version=${version}`;
}

function dispatch(cmd, values, engine, journal) {
  if (cmd === "EXIT" || cmd === "QUIT") {
    if (Object.keys(values).length > 0) throw new DomainError(ERR.ARG);
    return { line: null, stop: true };
  }
  if (cmd === "ADD" || cmd === "UPDATE" || cmd === "REMOVE") {
    return { line: mutate(engine, journal, cmd, values), stop: false };
  }
  if (cmd === "SCHEDULE") {
    if (Object.keys(values).length > 0) throw new DomainError(ERR.ARG);
    return { line: metrics.formatPlan(engine.schedule()), stop: false };
  }
  if (cmd === "FILTER") {
    return { line: metrics.formatFilter(engine.filter(values)), stop: false };
  }
  if (cmd === "REPORT") {
    if (Object.keys(values).length > 0) throw new DomainError(ERR.ARG);
    return { line: engine.report(journal.version()), stop: false };
  }
  if (cmd === "ROLLBACK") {
    const keys = Object.keys(values);
    if (keys.length !== 1 || keys[0] !== "version") throw new DomainError(ERR.ARG);
    const target = decodeInt(values.version, 0, journal.version());
    if (target === null) throw new DomainError(ERR.ARG);
    if (!journal.canRecord()) throw new DomainError(ERR.LIMIT);
    const version = engine.rollback(target, journal);
    return { line: `ROLLBACK restored=${target} version=${version}`, stop: false };
  }
  throw new DomainError(ERR.COMMAND);
}

function main() {
  const engine = createEngine();
  const journal = createJournal();
  const output = [];
  const text = fs.readFileSync(0, "utf8");
  for (const raw of text.split(/\r?\n/)) {
    const line = raw.trim();
    if (line.length === 0) continue;
    const request = parseLine(line);
    if (request === null) continue;
    if (request.error !== null) {
      output.push(`ERR ${request.error}`);
      continue;
    }
    try {
      const result = dispatch(request.cmd, request.values, engine, journal);
      if (result.line !== null) output.push(result.line);
      if (result.stop) break;
    } catch (err) {
      if (err instanceof DomainError) output.push(`ERR ${err.code}`);
      else output.push(`ERR ${ERR.ARG}`);
    }
  }
  if (output.length > 0) process.stdout.write(output.join("\n") + "\n");
}

main();
module.exports = { dispatch, main };
