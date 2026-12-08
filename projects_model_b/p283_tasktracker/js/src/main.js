"use strict";

const fs = require("fs");
const { splitTokens, parseUint } = require("./lexer");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createOps } = require("./ops");
const { parseFilter, filterTasks, rankTasks } = require("./search");
const { renderTask, renderRank, renderReport } = require("./metrics");

function emit(result, sink) {
  if (result.code === null) {
    sink.push(result.text);
  } else {
    sink.push("ERR " + result.code);
  }
}

function handleLine(line, ops, registry, sink) {
  const tokens = splitTokens(line);
  if (tokens.length === 0) {
    return false;
  }
  const command = tokens[0];
  if (command === "EXIT" || command === "QUIT") {
    return true;
  }
  if (command === "REGISTER") {
    emit(ops.register(tokens.slice(1)), sink);
  } else if (command === "UPDATE") {
    if (tokens.length < 3) {
      sink.push("ERR SYNTAX");
    } else {
      emit(ops.update(tokens[1], tokens.slice(2)), sink);
    }
  } else if (command === "REMOVE") {
    if (tokens.length !== 2) {
      sink.push("ERR SYNTAX");
    } else {
      emit(ops.remove(tokens[1]), sink);
    }
  } else if (command === "ROLLBACK") {
    if (tokens.length !== 2) {
      sink.push("ERR SYNTAX");
    } else {
      const parsed = parseUint(tokens[1], 1, 1000);
      if (parsed.code) {
        sink.push("ERR " + parsed.code);
      } else {
        emit(ops.rollback(parsed.value), sink);
      }
    }
  } else if (command === "FILTER") {
    const filtered = parseFilter(tokens.slice(1));
    if (filtered.code) {
      sink.push("ERR " + filtered.code);
    } else {
      const selected = filterTasks(registry.allTasks(), filtered.criteria);
      sink.push("OK FILTER " + selected.length);
      for (const task of selected) {
        sink.push(renderTask(task));
      }
    }
  } else if (command === "LEADERBOARD") {
    if (tokens.length !== 2) {
      sink.push("ERR SYNTAX");
    } else {
      const parsed = parseUint(tokens[1], 1, 100);
      if (parsed.code) {
        sink.push("ERR " + parsed.code);
      } else {
        const ranked = rankTasks(registry.allTasks(), parsed.value);
        sink.push("OK RANK " + ranked.length);
        ranked.forEach((task, index) => sink.push(renderRank(index + 1, task)));
      }
    }
  } else if (command === "REPORT") {
    if (tokens.length !== 1) {
      sink.push("ERR SYNTAX");
    } else {
      sink.push(renderReport(registry.allTasks()));
    }
  } else {
    sink.push("ERR UNKNOWN");
  }
  return false;
}

function runCli(input) {
  const registry = createRegistry();
  const journal = createJournal();
  const ops = createOps(registry, journal);
  const sink = [];
  const lines = input.split(/\r?\n/);
  for (const line of lines) {
    if (handleLine(line, ops, registry, sink)) {
      break;
    }
  }
  if (sink.length === 0) {
    return "";
  }
  return sink.join("\n") + "\n";
}

module.exports = { runCli, handleLine };

if (require.main === module) {
  const source = fs.readFileSync(0, "utf8");
  process.stdout.write(runCli(source));
}
