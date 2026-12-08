// Stdin command router for the Dungeon Hero simulation.

const fs = require("fs");
const domain = require("./domain");
const { createJournal } = require("./journal");
const { commandOf, normalized, toInt, tokenize, unpackPairs } = require("./lexer");
const metrics = require("./metrics");
const { createOperationEngine } = require("./ops");
const { createRegistry } = require("./registry");
const search = require("./search");

const COMMANDS = ["REGISTER", "ACT", "ROLLBACK", "FILTER", "LEADERBOARD", "REPORT", "EXIT", "QUIT"];
const PAIR_LIMIT = 1000000000;

function createCli() {
  const registry = createRegistry();
  const journal = createJournal();
  const engine = createOperationEngine(registry, journal);

  function register(tokens) {
    const allowed = ["hero", "class", "hp", "atk", "def", "gold", "floor"];
    const values = unpackPairs(tokens, allowed, allowed);
    if (values === null) {
      return "ERR SYNTAX";
    }
    if (!domain.validId(values.hero)) {
      return "ERR ARGS";
    }
    return engine.register(values, values.hero);
  }

  function act(tokens) {
    const values = unpackPairs(tokens, ["hero", "action", "power"], ["hero", "action", "power"]);
    if (values === null) {
      return "ERR SYNTAX";
    }
    if (!domain.validId(values.hero)) {
      return "ERR ARGS";
    }
    return engine.act(values, values.hero);
  }

  function rollback(tokens) {
    const values = unpackPairs(tokens, ["hero", "steps"], ["hero", "steps"]);
    if (values === null) {
      return "ERR SYNTAX";
    }
    if (!domain.validId(values.hero)) {
      return "ERR ARGS";
    }
    return engine.rollback(values.hero, toInt(values.steps, 1, 64));
  }

  function filter(tokens) {
    const values = unpackPairs(tokens, ["class", "status", "min_score", "max_hp"], []);
    if (values === null) {
      return "ERR SYNTAX";
    }
    if (Object.keys(values).length === 0) {
      return "ERR ARGS";
    }
    let className = null;
    let status = null;
    let minScore = null;
    let maxHp = null;
    if (Object.prototype.hasOwnProperty.call(values, "class")) {
      className = normalized(values["class"]);
      if (!domain.CLASSES.includes(className)) {
        return "ERR CLASS";
      }
    }
    if (Object.prototype.hasOwnProperty.call(values, "status")) {
      status = normalized(values.status);
      if (!domain.STATUSES.includes(status)) {
        return "ERR STATUS";
      }
    }
    if (Object.prototype.hasOwnProperty.call(values, "min_score")) {
      minScore = toInt(values.min_score, 0, PAIR_LIMIT);
      if (minScore === null) {
        return "ERR ARGS";
      }
    }
    if (Object.prototype.hasOwnProperty.call(values, "max_hp")) {
      maxHp = toInt(values.max_hp, 0, 9999);
      if (maxHp === null) {
        return "ERR ARGS";
      }
    }
    const selected = search.matching(registry.ordered(), className, status, minScore, maxHp);
    const lines = ["FILTER count=" + selected.length];
    if (selected.length === 0) {
      lines.push("EMPTY");
    } else {
      for (const hero of selected) {
        lines.push(metrics.renderHero(hero));
      }
    }
    return lines.join("\n");
  }

  function leaderboard(tokens) {
    const values = unpackPairs(tokens, ["top", "sort"], ["top"]);
    if (values === null) {
      return "ERR SYNTAX";
    }
    const top = toInt(values.top, 1, 100);
    if (top === null) {
      return "ERR ARGS";
    }
    const field = normalized(values.sort || "score");
    if (!domain.SORTS.includes(field)) {
      return "ERR ARGS";
    }
    const ranked = search.leaderboard(registry.ordered(), top, field);
    const lines = ["LEADERBOARD n=" + ranked.length + " sort=" + field];
    if (ranked.length === 0) {
      lines.push("EMPTY");
    } else {
      ranked.forEach((hero, index) => lines.push(metrics.renderRank(index + 1, hero)));
    }
    return lines.join("\n");
  }

  function report(tokens) {
    const values = unpackPairs(tokens, ["hero"], ["hero"]);
    if (values === null) {
      return "ERR SYNTAX";
    }
    const hero = registry.get(values.hero);
    if (hero === undefined) {
      return "ERR NOTFOUND";
    }
    const stats = metrics.evaluateMetrics(registry.ordered());
    return metrics.renderReport(hero) + "\n" + metrics.renderStats(stats);
  }

  function handle(line) {
    if (line.trim() === "") {
      return { lines: "", stop: false };
    }
    const tokens = tokenize(line);
    if (tokens === null) {
      return { lines: "ERR SYNTAX", stop: false };
    }
    const command = commandOf(tokens, COMMANDS);
    if (command === null) {
      return { lines: "ERR CMD", stop: false };
    }
    if (command === "EXIT" || command === "QUIT") {
      if (tokens.length !== 1) {
        return { lines: "ERR SYNTAX", stop: false };
      }
      return { lines: "BYE", stop: true };
    }
    if (command === "REGISTER") {
      return { lines: register(tokens.slice(1)), stop: false };
    }
    if (command === "ACT") {
      return { lines: act(tokens.slice(1)), stop: false };
    }
    if (command === "ROLLBACK") {
      return { lines: rollback(tokens.slice(1)), stop: false };
    }
    if (command === "FILTER") {
      return { lines: filter(tokens.slice(1)), stop: false };
    }
    if (command === "LEADERBOARD") {
      return { lines: leaderboard(tokens.slice(1)), stop: false };
    }
    return { lines: report(tokens.slice(1)), stop: false };
  }

  return { counters: registry.counters, handle };
}

function main() {
  const cli = createCli();
  const chunks = fs.readFileSync(0, "utf8").split(/\r?\n/);
  for (const line of chunks) {
    const result = cli.handle(line);
    if (result.lines !== "") {
      process.stdout.write(result.lines + "\n");
    }
    if (result.stop) {
      break;
    }
  }
}

main();
