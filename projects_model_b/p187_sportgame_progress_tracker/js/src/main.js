"use strict";

const fs = require("fs");
const {
  ProtocolError, parseLine, requireExact, requireOptional, readId, readBounded,
} = require("./lexer");
const {
  DomainError, MUTATING_COMMANDS, QUERY_COMMANDS, validateSport,
} = require("./domain");
const { createOperationEngine } = require("./ops");
const { createRankingService } = require("./search");
const { evaluateMetrics, formatReport, formatRank } = require("./metrics");

function createRouter() {
  const operations = createOperationEngine();
  const ranking = createRankingService(operations.repository);

  function mutate(command, params) {
    if (command === "REGISTER") {
      requireExact(params, ["athlete", "sport"]);
      const clean = {
        athlete: readId(params.athlete),
        sport: validateSport(params.sport),
      };
      return operations.applyRegister(clean);
    }
    if (command === "LOG" || command === "UPDATE") {
      requireExact(params, ["athlete", "game", "score", "minutes"]);
      const clean = {
        athlete: readId(params.athlete),
        game: readId(params.game),
        score: readBounded(params.score, 0, 1000),
        minutes: readBounded(params.minutes, 1, 600),
      };
      if (command === "LOG") {
        return operations.applyLog(clean);
      }
      return operations.applyUpdate(clean);
    }
    if (command === "REMOVE") {
      requireExact(params, ["athlete", "game"]);
      return operations.applyRemove({
        athlete: readId(params.athlete),
        game: readId(params.game),
      });
    }
    requireExact(params, ["steps"]);
    return operations.applyRollback({ steps: readBounded(params.steps, 1, 100) });
  }

  function query(command, params) {
    if (command === "REPORT") {
      requireExact(params, ["athlete"]);
      const athlete = operations.repository.lookup(readId(params.athlete));
      const stats = evaluateMetrics(athlete.records);
      return { ok: true, lines: [formatReport(athlete, stats)], stop: false };
    }
    requireOptional(params, ["sport"], ["limit"]);
    const sport = validateSport(params.sport);
    const limit = readBounded(params.limit === undefined ? "3" : params.limit, 1, 20);
    const ranked = ranking.leaderboard(sport, limit);
    return { ok: true, lines: formatRank(sport, ranked.total, ranked.rows), stop: false };
  }

  function handle(command, params) {
    try {
      if (command === "EXIT" || command === "QUIT") {
        requireExact(params, []);
        return { ok: true, lines: [], error: "", stop: true };
      }
      if (MUTATING_COMMANDS.has(command)) {
        return mutate(command, params);
      }
      if (QUERY_COMMANDS.has(command)) {
        return query(command, params);
      }
      return { ok: false, lines: [], error: "UNKNOWN_CMD", stop: false };
    } catch (error) {
      if (error instanceof ProtocolError || error instanceof DomainError) {
        return { ok: false, lines: [], error: error.code, stop: false };
      }
      throw error;
    }
  }

  function run() {
    const source = fs.readFileSync(0, "utf8");
    const lines = source.split(/\r?\n/);
    for (const raw of lines) {
      let parsed;
      try {
        parsed = parseLine(raw);
      } catch (error) {
        if (error instanceof ProtocolError) {
          console.log(`ERR ${error.code}`);
          continue;
        }
        throw error;
      }
      if (parsed === null) {
        continue;
      }
      const result = handle(parsed[0], parsed[1]);
      for (const line of result.lines) {
        console.log(line);
      }
      if (result.error) {
        console.log(`ERR ${result.error}`);
      }
      if (result.stop) {
        break;
      }
    }
    return 0;
  }

  return { operations, ranking, handle, run };
}

if (require.main === module) {
  process.exitCode = createRouter().run();
}

module.exports = { createRouter };
