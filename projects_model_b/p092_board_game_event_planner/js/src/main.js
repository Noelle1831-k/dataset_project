"use strict";

const fs = require("fs");
const { DomainError } = require("./domain");
const { decodeCommand, LexError, parseInteger, parseWord, requireFields, tokenize } = require("./lexer");
const { createJournal } = require("./journal");
const { evaluateMetrics, renderSummary } = require("./metrics");
const { createOperationEngine } = require("./ops");
const { createRegistry } = require("./registry");
const { createSearch } = require("./search");

function createCli() {
  const registry = createRegistry();
  const journal = createJournal();
  const engine = createOperationEngine(registry, journal);
  const search = createSearch();

  function handleReport(fields) {
    requireFields(fields, ["event"], ["maxcomplexity", "maxminutes"]);
    const event = registry.resolveEvent(parseWord(fields.event));
    const maxComplexity = parseInteger(fields.maxcomplexity ?? "5", 1, 5);
    const maxMinutes = parseInteger(fields.maxminutes ?? "600", 1, 600);
    const summary = evaluateMetrics(event);
    const games = search.eligibleGames(registry, event, maxComplexity, maxMinutes);
    const lines = renderSummary(event, summary);
    lines.push(...search.renderRecommendations(event.id, games));
    lines.push(...search.renderTop(event.id, search.topSessions(event)));
    return lines;
  }

  function dispatch(name, fields) {
    switch (name) {
      case "EVENT":
        return engine.createEvent(fields);
      case "GAME":
        return engine.createGame(fields);
      case "JOIN":
        return engine.join(fields);
      case "PLAN":
        return engine.plan(fields);
      case "CANCEL":
        return engine.cancel(fields);
      case "REPORT":
        return handleReport(fields);
      case "UNDO":
        return engine.undo(fields);
      default:
        throw new LexError("UNKNOWN_COMMAND");
    }
  }

  function run(input) {
    const lines = input.split(/\r?\n/);
    for (const raw of lines) {
      const tokens = tokenize(raw);
      if (tokens.length === 0) {
        continue;
      }
      try {
        const command = decodeCommand(tokens);
        if (command.name === "EXIT" || command.name === "QUIT") {
          break;
        }
        for (const line of dispatch(command.name, command.fields)) {
          console.log(line);
        }
      } catch (error) {
        const code = error instanceof LexError || error instanceof DomainError
          ? error.code
          : "BAD_ARG";
        console.log(`ERR ${code}`);
      }
    }
  }

  return { run };
}

if (require.main === module) {
  const cli = createCli();
  cli.run(fs.readFileSync(0, "utf8"));
}
