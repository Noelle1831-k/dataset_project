"use strict";

const fs = require("fs");
const domain = require("./domain");
const lexer = require("./lexer");
const search = require("./search");
const { evaluateMetrics, renderInspect } = require("./metrics");
const { createOperations } = require("./ops");

function createCli() {
  const engine = createOperations();
  const metrics = evaluateMetrics(engine.registry);

  function handleFilter(tokens) {
    if (tokens.length !== 5) return ["ERR SYNTAX"];
    const kind = tokens[1];
    const status = tokens[2];
    const op = tokens[3];
    if (!search.isKindToken(kind)) return ["ERR BAD_KIND"];
    if (status !== "ALL" && !domain.STATUSES.includes(status)) return ["ERR BAD_ARG"];
    if (!search.COMPARATORS.includes(op)) return ["ERR BAD_OP"];
    const target = lexer.parseInteger(tokens[4], domain.VALUE_LIMIT);
    if (!target.ok) return ["ERR BAD_VALUE"];
    return search.renderFilterBlock(
      search.filterRecords(engine.registry, kind, status, op, target.value)
    );
  }

  function handleLeaderboard(tokens) {
    if (tokens.length !== 3) return ["ERR SYNTAX"];
    if (!search.isKindToken(tokens[2])) return ["ERR BAD_KIND"];
    const limit = lexer.parseUnsigned(tokens[1], 100);
    if (!limit.ok) return ["ERR BAD_ARG"];
    return search.renderLeaderboardBlock(
      search.buildLeaderboard(engine.registry, limit.value, tokens[2])
    );
  }

  function handleReport(tokens) {
    if (tokens.length > 2) return ["ERR SYNTAX"];
    const kind = tokens.length === 1 ? "ALL" : tokens[1];
    if (!search.isKindToken(kind)) return ["ERR BAD_KIND"];
    return metrics.report(kind);
  }

  function handleInspect(tokens) {
    if (tokens.length !== 2) return ["ERR SYNTAX"];
    const rid = lexer.parseUnsigned(tokens[1], 1000000000);
    if (!rid.ok) return ["ERR BAD_ARG"];
    return renderInspect(engine.registry.get(rid.value));
  }

  const handlers = {
    REGISTER: engine.register,
    UPDATE: engine.update,
    REMOVE: engine.remove,
    ROLLBACK: engine.rollback,
    FILTER: handleFilter,
    LEADERBOARD: handleLeaderboard,
    REPORT: handleReport,
    INSPECT: handleInspect
  };

  function run(text) {
    const output = [];
    const lines = text.split(/\r?\n/);
    for (let index = 0; index < lines.length; index += 1) {
      const tokens = lexer.tokenize(lines[index]);
      if (tokens === null) continue;
      if (tokens.length === 0) {
        output.push("ERR SYNTAX");
        continue;
      }
      const word = tokens[0].toUpperCase();
      if (word === "EXIT" || word === "QUIT") break;
      const handler = handlers[word];
      if (handler === undefined) {
        output.push("ERR UNKNOWN_CMD");
        continue;
      }
      handler(tokens).forEach((line) => output.push(line));
    }
    return output;
  }

  return { run, engine, metrics, handlers };
}

function main() {
  const cli = createCli();
  const output = cli.run(fs.readFileSync(0, "utf8"));
  if (output.length > 0) process.stdout.write(output.join("\n") + "\n");
  return 0;
}

if (require.main === module) {
  process.exitCode = main();
}

module.exports = { createCli, main };
