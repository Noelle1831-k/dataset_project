// Branching command router and stdin-to-stdout engine loop.
const fs = require("fs");
const { METRICS } = require("./domain");
const { ParseError, asChoice, asInt, requireKeys, tokenize } = require("./lexer");
const { createJournal } = require("./journal");
const { leaderboardLines, reportLines } = require("./metrics");
const { DomainError, addExercise, generatePlan, logSession, register } = require("./ops");
const { createRegistry } = require("./registry");
const { leaderboard } = require("./search");

function handleLine(command, args, registry, journal) {
  if (command === "REGISTER") {
    return register(registry, journal, args);
  }
  if (command === "ADDEX") {
    return addExercise(registry, journal, args);
  }
  if (command === "PLAN") {
    return generatePlan(registry, args);
  }
  if (command === "LOG") {
    return logSession(registry, journal, args);
  }
  if (command === "REPORT") {
    requireKeys(args, ["user"]);
    const profile = registry.getProfile(args.user);
    if (profile === undefined) {
      throw new DomainError("NOT_FOUND");
    }
    return reportLines(profile);
  }
  if (command === "LEADERBOARD") {
    requireKeys(args, ["metric", "limit"]);
    const metric = asChoice(args, "metric", METRICS);
    const limit = asInt(args, "limit", 1, 20);
    return leaderboardLines(metric, leaderboard(registry, metric, limit));
  }
  if (command === "ROLLBACK") {
    requireKeys(args, ["steps"]);
    const steps = asInt(args, "steps", 1, 100);
    const restored = journal.rollback(registry, steps);
    return [`OK ROLLBACK steps=${steps} restored=${restored}`];
  }
  throw new DomainError("COMMAND");
}

function runEngine(source) {
  const registry = createRegistry();
  const journal = createJournal();
  const output = [];
  for (const raw of source.split(/\r?\n/)) {
    try {
      const parsed = tokenize(raw);
      if (parsed.command === "") {
        continue;
      }
      if (parsed.command === "EXIT" || parsed.command === "QUIT") {
        if (Object.keys(parsed.args).length > 0) {
          throw new ParseError("ARGS");
        }
        break;
      }
      for (const line of handleLine(parsed.command, parsed.args, registry, journal)) {
        output.push(line);
      }
    } catch (failure) {
      if (failure instanceof ParseError || failure instanceof DomainError) {
        output.push(`ERR ${failure.code}`);
      } else {
        throw failure;
      }
    }
  }
  if (output.length > 0) {
    process.stdout.write(output.join("\n") + "\n");
  }
  return 0;
}

if (require.main === module) {
  process.exitCode = runEngine(fs.readFileSync(0, "utf8"));
}

module.exports = { handleLine, runEngine };
