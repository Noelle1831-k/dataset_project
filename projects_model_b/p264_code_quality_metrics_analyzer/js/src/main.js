"use strict";

const fs = require("fs");
const domain = require("./domain");
const metrics = require("./metrics");
const { tokenizeLine, parseInteger, isValidId, hasExactKeys } = require("./lexer");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createOperationEngine } = require("./ops");
const { filterProjects, leaderboard } = require("./search");

function handleRegister(line, engine) {
  const keys = ["id", "complexity", "duplication", "coverage", "style"];
  if (!hasExactKeys(line, keys) || !isValidId(line.args.id)) return ["ERR BAD_ARGS"];
  const values = {};
  for (const name of domain.FIELDS) values[name] = parseInteger(line.args[name]);
  if (domain.FIELDS.some((name) => values[name] === null)) return ["ERR BAD_VALUE"];
  if (domain.FIELDS.some((name) => !domain.inBounds(name, values[name]))) {
    return ["ERR BAD_VALUE"];
  }
  const outcome = engine.register(domain.makeProject(line.args.id, values));
  return outcome.ok ? outcome.lines : [outcome.code];
}

function handleUpdate(line, engine) {
  if (!hasExactKeys(line, ["id", "field", "value"])) return ["ERR BAD_ARGS"];
  if (!isValidId(line.args.id) || !domain.FIELDS.includes(line.args.field)) {
    return ["ERR BAD_ARGS"];
  }
  const value = parseInteger(line.args.value);
  if (value === null || !domain.inBounds(line.args.field, value)) {
    return ["ERR BAD_VALUE"];
  }
  const outcome = engine.update(line.args.id, line.args.field, value);
  return outcome.ok ? outcome.lines : [outcome.code];
}

function handleRemove(line, engine) {
  if (!hasExactKeys(line, ["id"]) || !isValidId(line.args.id)) return ["ERR BAD_ARGS"];
  const outcome = engine.remove(line.args.id);
  return outcome.ok ? outcome.lines : [outcome.code];
}

function handleReport(line, engine) {
  if (!hasExactKeys(line, ["id"]) || !isValidId(line.args.id)) return ["ERR BAD_ARGS"];
  const project = engine.registry.get(line.args.id);
  return project === null ? ["ERR NOT_FOUND"] : [metrics.reportLine(project)];
}

function handleFilter(line, engine) {
  if (!hasExactKeys(line, ["field", "min", "max"])) return ["ERR BAD_ARGS"];
  if (!domain.FIELDS.includes(line.args.field)) return ["ERR BAD_ARGS"];
  const minimum = parseInteger(line.args.min);
  const maximum = parseInteger(line.args.max);
  if (minimum === null || maximum === null || minimum > maximum) return ["ERR BAD_VALUE"];
  const rows = filterProjects(engine.registry.all(), line.args.field, minimum, maximum);
  return [`FILTER count=${rows.length}`, ...rows.map((project) => metrics.projectLine(project))];
}

function handleLeaderboard(line, engine) {
  if (!hasExactKeys(line, ["k"])) return ["ERR BAD_ARGS"];
  const count = parseInteger(line.args.k);
  if (count === null || count < 1 || count > 1000) return ["ERR BAD_VALUE"];
  const rows = leaderboard(engine.registry.all(), count);
  return [
    `LEADERBOARD count=${rows.length}`,
    ...rows.map((project, index) => metrics.rankLine(index + 1, project)),
  ];
}

function handleRollback(line, engine) {
  if (!hasExactKeys(line, ["steps"])) return ["ERR BAD_ARGS"];
  const steps = parseInteger(line.args.steps);
  if (steps === null || steps < 1 || steps > 1000) return ["ERR BAD_VALUE"];
  const outcome = engine.rollback(steps);
  return outcome.ok ? outcome.lines : [outcome.code];
}

function route(line, engine) {
  const handlers = {
    REGISTER: handleRegister,
    UPDATE: handleUpdate,
    REMOVE: handleRemove,
    REPORT: handleReport,
    FILTER: handleFilter,
    LEADERBOARD: handleLeaderboard,
    ROLLBACK: handleRollback,
  };
  return Object.prototype.hasOwnProperty.call(handlers, line.command)
    ? handlers[line.command](line, engine)
    : ["ERR UNKNOWN"];
}

function main() {
  const engine = createOperationEngine(createRegistry(), createJournal());
  const output = [];
  const source = fs.readFileSync(0, "utf8");
  for (const raw of source.split(/\r?\n/)) {
    const line = tokenizeLine(raw);
    if (line === null) continue;
    if (line.command === "EXIT" || line.command === "QUIT") break;
    if (line.error) {
      output.push(line.error);
      continue;
    }
    output.push(...route(line, engine));
  }
  if (output.length > 0) process.stdout.write(`${output.join("\n")}\n`);
}

main();
