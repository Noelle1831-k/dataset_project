"use strict";

// stdin/stdout command router for the deterministic league engine.

const fs = require("fs");
const domain = require("./domain");
const lexer = require("./lexer");
const { createJournal } = require("./journal");
const { createOperationEngine } = require("./ops");
const { createRegistry } = require("./registry");
const { filterTeams, leaderboard } = require("./search");
const { leagueReport, teamReport } = require("./metrics");

function emit(output) {
  if (Array.isArray(output)) {
    for (const line of output) {
      console.log(line);
    }
  } else if (output !== null && output !== undefined) {
    console.log(output);
  }
}

function runMutation(journal, registry, handler, params) {
  const snapshot = journal.capture(registry);
  const output = handler(params);
  journal.commit(snapshot);
  return output;
}

function route(command, params, registry, engine, journal) {
  if (command === "EXIT" || command === "QUIT") {
    lexer.ensureKeys(params, []);
    return { lines: null, stop: true };
  }
  if (command === "REGISTER") {
    return { lines: runMutation(journal, registry, engine.register, params), stop: false };
  }
  if (command === "CONTRACT") {
    return { lines: runMutation(journal, registry, engine.contract, params), stop: false };
  }
  if (command === "PLAY") {
    return { lines: runMutation(journal, registry, engine.play, params), stop: false };
  }
  if (command === "ROLLBACK") {
    lexer.ensureKeys(params, ["steps"]);
    const steps = lexer.requireInt(params, "steps", 1, domain.MAX_STEPS);
    return { lines: journal.rollback(registry, steps), stop: false };
  }
  if (command === "FILTER") {
    lexer.ensureKeys(params, ["min_points", "max_budget"]);
    const minPoints = lexer.requireInt(params, "min_points", 0, 1000);
    const maxBudget = lexer.requireInt(params, "max_budget", 0, 5000000);
    return { lines: filterTeams(registry, minPoints, maxBudget), stop: false };
  }
  if (command === "LEADERBOARD") {
    lexer.ensureKeys(params, ["limit"]);
    const limit = lexer.requireInt(params, "limit", 1, domain.MAX_TEAMS);
    return { lines: leaderboard(registry, limit), stop: false };
  }
  if (command === "REPORT") {
    const keys = Object.keys(params);
    if (keys.length === 0) {
      return { lines: leagueReport(registry), stop: false };
    }
    if (keys.length !== 1 || params.id === undefined) {
      lexer.fail("SYNTAX");
    }
    const teamId = lexer.requireIdent(params, "id", 8);
    return { lines: teamReport(registry, teamId), stop: false };
  }
  lexer.fail("SYNTAX");
}

function run() {
  const registry = createRegistry();
  const engine = createOperationEngine(registry);
  const journal = createJournal();
  const input = fs.readFileSync(0, "utf8").split(/\r?\n/);
  for (let index = 0; index < input.length; index += 1) {
    const line = input[index];
    if (line.trim() === "") {
      continue;
    }
    try {
      const parsed = lexer.parseCommand(line);
      const result = route(parsed.command, parsed.params, registry, engine, journal);
      emit(result.lines);
      if (result.stop) {
        break;
      }
    } catch (error) {
      if (error instanceof lexer.ProtocolError) {
        console.log(`ERR ${error.code}`);
      } else {
        console.log("ERR SYNTAX");
      }
    }
  }
  return 0;
}

process.exitCode = run();
