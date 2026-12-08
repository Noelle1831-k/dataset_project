"use strict";
// stdin/stdout router and line-protocol loop.
const fs = require("fs");
const { isIdentifier } = require("./domain");
const { createJournal } = require("./journal");
const { ProtocolError, checkKeys, tokenizeLine } = require("./lexer");
const { reportLine, summaryLine } = require("./metrics");
const { createOperations } = require("./ops");
const { createRegistry } = require("./registry");
const { filterPhotos, rowLine } = require("./search");

function handleReport(pairs, repository) {
  checkKeys(pairs, ["id"]);
  if (Object.prototype.hasOwnProperty.call(pairs, "id")) {
    if (!isIdentifier(pairs.id)) throw new ProtocolError("ARG");
    const photo = repository.get(pairs.id);
    if (!photo) throw new ProtocolError("NOT_FOUND");
    return [reportLine(photo)];
  }
  return [summaryLine(repository.all())];
}

function dispatchCommand(parsed, repository, operations) {
  const { command, pairs } = parsed;
  if (command === "EXIT" || command === "QUIT") {
    if (Object.keys(pairs).length > 0) throw new ProtocolError("SYNTAX");
    return { lines: [], stop: true };
  }
  if (command === "REGISTER") {
    return { lines: operations.register(pairs), stop: false };
  }
  if (command === "MASK") {
    return { lines: operations.mask(pairs), stop: false };
  }
  if (command === "REPLACE") {
    return { lines: operations.replace(pairs), stop: false };
  }
  if (command === "REFINE") {
    return { lines: operations.refine(pairs), stop: false };
  }
  if (command === "ROLLBACK") {
    return { lines: operations.rollback(pairs), stop: false };
  }
  if (command === "FILTER") {
    const result = filterPhotos(repository.all(), pairs);
    const rows = result.rows.map((photo) => rowLine(photo));
    return { lines: [`OK FILTER count=${result.count}`].concat(rows) };
  }
  if (command === "REPORT") {
    return { lines: handleReport(pairs, repository), stop: false };
  }
  throw new ProtocolError("SYNTAX");
}

function runCli(source) {
  const repository = createRegistry();
  const journal = createJournal();
  const operations = createOperations(repository, journal);
  const output = [];
  const lines = source.split(/\r?\n/);
  for (let index = 0; index < lines.length; index += 1) {
    const line = lines[index];
    if (!line.trim()) continue;
    try {
      const parsed = tokenizeLine(line);
      const result = dispatchCommand(parsed, repository, operations);
      if (result.lines) output.push(...result.lines);
      if (result.stop) break;
    } catch (error) {
      output.push(`ERR ${error instanceof ProtocolError ? error.code : "SYNTAX"}`);
    }
  }
  if (output.length > 0) process.stdout.write(`${output.join("\n")}\n`);
}

if (require.main === module) {
  runCli(fs.readFileSync(0, "utf8"));
}

module.exports = { handleReport, dispatchCommand, runCli };
