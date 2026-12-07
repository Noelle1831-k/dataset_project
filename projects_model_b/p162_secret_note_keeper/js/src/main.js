"use strict";

const fs = require("fs");
const domain = require("./domain");
const lexer = require("./lexer");
const metrics = require("./metrics");
const search = require("./search");
const { createEngine, BAD_ERR } = require("./ops");
const { createJournal } = require("./journal");
const { createRegistry } = require("./registry");

const STOP_WORDS = ["EXIT", "QUIT"];

function validNotebook(token) {
  return token === "*" || lexer.tokenOk(token, domain.MAX_NOTEBOOK);
}

function handleFind(registry, args) {
  const [notebook, minimum, order, limit] = args;
  let minPriority;
  let maxRows;
  try {
    minPriority = lexer.decodeInt(minimum);
    maxRows = lexer.decodeInt(limit);
  } catch (error) {
    return [BAD_ERR];
  }
  if (!validNotebook(notebook) || !domain.SORTS.includes(order)) {
    return [BAD_ERR];
  }
  if (minPriority < domain.MIN_PRIORITY || minPriority > domain.MAX_PRIORITY) {
    return ["ERR RANGE"];
  }
  if (maxRows < 1 || maxRows > 100) {
    return ["ERR RANGE"];
  }
  const matches = search.filterNotes(registry.allNotes(), notebook, minPriority);
  const ordered = search.sortNotes(matches, order).slice(0, maxRows);
  if (!ordered.length) {
    return ["NONE"];
  }
  const lines = ordered.map(metrics.renderListNote);
  lines.push(`COUNT n=${ordered.length}`);
  return lines;
}

function handleReport(registry, args) {
  const [notebook, limitToken] = args;
  let limit;
  try {
    limit = lexer.decodeInt(limitToken);
  } catch (error) {
    return [BAD_ERR];
  }
  if (!validNotebook(notebook)) {
    return [BAD_ERR];
  }
  if (limit < 1 || limit > 100) {
    return ["ERR RANGE"];
  }
  const matches = search.filterNotes(registry.allNotes(), notebook, 0);
  const shown = search.rankNotes(matches, limit);
  return metrics.buildReport(matches, shown);
}

function dispatch(engine, command, args) {
  const registry = engine.registry;
  if (command === "ADD") {
    return { lines: engine.add(args).lines, stop: false };
  }
  if (command === "EDIT") {
    return { lines: engine.edit(args).lines, stop: false };
  }
  if (command === "DELETE") {
    return { lines: engine.delete(args).lines, stop: false };
  }
  if (command === "UNDO") {
    return { lines: engine.undo(args).lines, stop: false };
  }
  if (command === "SHOW") {
    let noteId;
    try {
      noteId = lexer.decodeInt(args[0]);
    } catch (error) {
      return { lines: [BAD_ERR], stop: false };
    }
    const note = registry.get(noteId);
    if (note === undefined) {
      return { lines: ["ERR NOT_FOUND"], stop: false };
    }
    return { lines: [metrics.renderNote(note)], stop: false };
  }
  if (command === "FIND") {
    return { lines: handleFind(registry, args), stop: false };
  }
  if (command === "REPORT") {
    return { lines: handleReport(registry, args), stop: false };
  }
  return { lines: [BAD_ERR], stop: false };
}

function run(input) {
  const registry = createRegistry();
  const journal = createJournal();
  const engine = createEngine(registry, journal);
  engine.registry = registry;
  const lines = input.split(/\r?\n/);
  const output = [];
  for (let index = 0; index < lines.length; index += 1) {
    const raw = lines[index];
    let parts;
    try {
      parts = lexer.tokenize(raw);
    } catch (error) {
      output.push(BAD_ERR);
      continue;
    }
    if (!parts.length) {
      continue;
    }
    if (STOP_WORDS.includes(parts[0])) {
      if (parts.length !== 1) {
        output.push(BAD_ERR);
        continue;
      }
      break;
    }
    let parsed;
    try {
      parsed = lexer.parseCommand(raw);
    } catch (error) {
      output.push(BAD_ERR);
      continue;
    }
    const result = dispatch(engine, parsed.command, parsed.args);
    output.push(...result.lines);
    if (result.stop) {
      break;
    }
  }
  return output;
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  const output = run(input);
  if (output.length) {
    process.stdout.write(output.join("\n") + "\n");
  }
  return 0;
}

if (require.main === module) {
  process.exitCode = main();
}

module.exports = { run, dispatch, handleFind, handleReport };
