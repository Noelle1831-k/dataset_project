"use strict";

const fs = require("fs");
const domain = require("./domain");
const { createJournal } = require("./journal");
const { evaluateMetrics, renderRank, renderTask } = require("./metrics");
const { createOperations } = require("./ops");
const { createRegistry } = require("./registry");
const search = require("./search");
const { ParseError, need, parseEnum, parseInteger, parseTitle, parseWindow, tokenize } = require("./lexer");

function parseUpdate(pairs) {
  need(pairs, "id");
  const changes = {};
  if ("title" in pairs) changes.title = parseTitle(pairs.title);
  if ("priority" in pairs) changes.priority = parseInteger(pairs.priority, 1, 5);
  if ("duration" in pairs) {
    changes.duration = parseInteger(pairs.duration, 5, 480);
    if (changes.duration % 5 !== 0) throw new ParseError("E_VALUE");
  }
  if ("window" in pairs) changes.window = parseWindow(pairs.window);
  if ("category" in pairs) changes.category = parseEnum(pairs.category, domain.CATEGORIES);
  if ("status" in pairs) changes.status = parseEnum(pairs.status, domain.STATUSES);
  if (Object.keys(changes).length === 0) throw new ParseError("E_ARGS");
  return [parseInteger(pairs.id, 1, 999999), changes];
}

function parseFilter(pairs) {
  const spec = {};
  for (const key of ["category", "status"]) {
    if (key in pairs) spec[key] = parseEnum(pairs[key], key === "category" ? domain.CATEGORIES : domain.STATUSES);
  }
  for (const key of ["priority", "priority_min", "priority_max"]) {
    if (key in pairs) spec[key] = parseInteger(pairs[key], 1, 5);
  }
  if ("min_slack" in pairs) spec.min_slack = parseInteger(pairs.min_slack, 0, 1440);
  if ("window" in pairs) spec.window = parseWindow(pairs.window);
  return spec;
}

function dispatch(command, pairs, registry, journal, engine) {
  if (command === "EXIT" || command === "QUIT") return ["__STOP__"];
  if (command === "FILTER") {
    const spec = parseFilter(pairs);
    if (spec.priority_min !== undefined && spec.priority_max !== undefined &&
        spec.priority_min > spec.priority_max) return ["ERR E_VALUE"];
    const found = search.filterTasks(registry.allTasks(), spec);
    return found.map(renderTask).concat(`COUNT n=${found.length}`);
  }
  if (command === "LEADERBOARD") {
    need(pairs, "metric");
    const metric = parseEnum(pairs.metric, new Set(["priority", "duration", "start", "slack"]));
    const count = "k" in pairs ? parseInteger(pairs.k, 1, 10) : 5;
    const category = "category" in pairs ? parseEnum(pairs.category, domain.CATEGORIES) : null;
    const status = "status" in pairs ? parseEnum(pairs.status, domain.STATUSES) : null;
    const ranked = search.leaderboard(registry.allTasks(), metric, count, category, status);
    const rows = ranked.map((task, index) =>
      renderRank(index + 1, task, metric, search.metricValue(task, metric)));
    return rows.concat(`COUNT n=${ranked.length}`);
  }
  if (command === "REGISTER") {
    need(pairs, "id", "title", "priority", "duration", "window", "category");
    const window = parseWindow(pairs.window);
    const task = domain.validateTask(domain.createTask({
      id: parseInteger(pairs.id, 1, 999999), title: parseTitle(pairs.title),
      priority: parseInteger(pairs.priority, 1, 5),
      duration: parseInteger(pairs.duration, 5, 480),
      window_start: window[0], window_end: window[1],
      category: parseEnum(pairs.category, domain.CATEGORIES),
      status: "status" in pairs ? parseEnum(pairs.status, domain.STATUSES) : "ACTIVE",
    }));
    if (task.duration % 5 !== 0) throw new ParseError("E_VALUE");
    return engine.register(task).lines;
  }
  if (command === "UPDATE") {
    const [id, changes] = parseUpdate(pairs);
    return engine.update(id, changes).lines;
  }
  if (command === "REMOVE") {
    need(pairs, "id");
    return engine.remove(parseInteger(pairs.id, 1, 999999)).lines;
  }
  if (command === "ROLLBACK") {
    need(pairs, "steps");
    return journal.rollback(parseInteger(pairs.steps, 1, 1000000000)).lines;
  }
  if (command === "REPORT") return [evaluateMetrics(registry.allTasks())];
  return ["ERR E_SYNTAX"];
}

function main() {
  const registry = createRegistry();
  const journal = createJournal(registry);
  const engine = createOperations(registry, journal);
  const lines = fs.readFileSync(0, "utf8").split(/\r?\n/);
  for (const raw of lines) {
    const parsed = tokenize(raw);
    if (parsed.command === null) continue;
    if (parsed.error !== null) {
      process.stdout.write("ERR " + parsed.error + "\n");
      continue;
    }
    let output;
    try {
      output = dispatch(parsed.command, parsed.pairs, registry, journal, engine);
    } catch (exc) {
      output = ["ERR " + (exc.code || "E_VALUE")];
    }
    if (output[0] === "__STOP__") break;
    process.stdout.write(output.join("\n") + "\n");
  }
}

main();
