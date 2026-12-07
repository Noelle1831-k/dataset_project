"use strict";

const fs = require("fs");
const lex = require("./lexer");
const journalModule = require("./journal");
const metrics = require("./metrics");
const ops = require("./ops");
const registryModule = require("./registry");
const search = require("./search");

const COMMANDS = [
  "REGISTER",
  "RECORD",
  "UPDATE",
  "REMOVE",
  "ROLLBACK",
  "LEADERBOARD",
  "REPORT",
];

function createApplication() {
  const registry = registryModule.createRegistry();
  const journal = journalModule.createJournal();
  const engine = ops.createEngine(registry, journal);

  function leaderboard(fields) {
    const query = search.parseLeaderboard(fields);
    const players = search.filterPlayers(registry, query.sport, query.minGames);
    if (players.length === 0) {
      throw new lex.ProtocolError("EMPTY", "leaderboard");
    }
    const rows = search.rankPlayers(players, query.metric, query.top);
    const lines = ["LEADERBOARD metric=" + query.metric + " top=" + query.top];
    lines.push(...metrics.renderRanking(rows, query.metric));
    lines.push("END count=" + rows.length);
    return lines;
  }

  function report(fields) {
    const query = search.parseReport(fields);
    if (query.kind === "player") {
      const player = registry.get(query.id);
      if (player === undefined) {
        throw new lex.ProtocolError("NOT_FOUND", "id=" + query.id);
      }
      return [metrics.renderPlayer(player)];
    }
    const players = search.filterPlayers(registry, query.sport, query.minGames);
    const data = metrics.summarize(players);
    if (data === null) {
      throw new lex.ProtocolError("EMPTY", "report");
    }
    return metrics.renderSummary(data);
  }

  function execute(command, fields) {
    if (command === "REGISTER") {
      return [engine.register(fields)];
    }
    if (command === "RECORD") {
      return [engine.record(fields)];
    }
    if (command === "UPDATE") {
      return [engine.update(fields)];
    }
    if (command === "REMOVE") {
      return [engine.remove(fields)];
    }
    if (command === "ROLLBACK") {
      return [engine.rollback(fields)];
    }
    if (command === "LEADERBOARD") {
      return leaderboard(fields);
    }
    if (command === "REPORT") {
      return report(fields);
    }
    throw new lex.ProtocolError("SYNTAX", "command=" + command);
  }

  return { execute };
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  const application = createApplication();
  const output = [];
  const lines = input.split(/\r?\n/);
  for (const line of lines) {
    const tokens = lex.splitLine(line);
    if (tokens.length === 0) {
      continue;
    }
    try {
      const parsed = lex.parseFields(tokens);
      if (parsed.command === "EXIT" || parsed.command === "QUIT") {
        if (Object.keys(parsed.fields).length > 0) {
          throw new lex.ProtocolError("SYNTAX", "exit_fields");
        }
        break;
      }
      const produced = application.execute(parsed.command, parsed.fields);
      for (const text of produced) {
        output.push(text);
      }
    } catch (error) {
      if (error instanceof lex.ProtocolError) {
        output.push("ERR " + error.code + (error.detail ? " " + error.detail : ""));
      } else {
        output.push("ERR SYNTAX internal");
      }
    }
  }
  if (output.length > 0) {
    process.stdout.write(output.join("\n") + "\n");
  }
  process.exitCode = 0;
}

if (require.main === module) {
  main();
}

module.exports = { createApplication, main, COMMANDS };
