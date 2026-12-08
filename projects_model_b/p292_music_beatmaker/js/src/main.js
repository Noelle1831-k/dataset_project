"use strict";

const fs = require("fs");
const { InputError, asChoice, asInt, asWord, parseLine } = require("./lexer");
const { createConfig } = require("./domain");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createEngine } = require("./ops");
const search = require("./search");
const metrics = require("./metrics");

const FIELDS = {
  DEFINE: ["id", "sound", "steps", "velocity"],
  PLACE: ["id", "step", "velocity"],
  REMOVE: ["id", "step"],
  CONFIG: ["bpm", "swing", "quantize"],
  FILTER: ["sound", "min_hits", "max_hits", "order", "top"],
  ROLLBACK: ["count"],
  REPORT: ["id", "mode", "metric", "top"],
  EXIT: [],
  QUIT: [],
};

function validateFields(verb, fields) {
  const allowed = FIELDS[verb];
  for (const key of Object.keys(fields)) {
    if (!allowed.includes(key)) throw new InputError("BAD_FIELD", "unknown field " + key);
  }
}

function handleReport(engine, fields) {
  const mode = asChoice(fields, "mode", ["summary", "leaderboard"], "detail");
  if (mode === "detail") {
    const ident = asWord(fields, "id");
    if ("mode" in fields || "metric" in fields || "top" in fields) {
      throw new InputError("BAD_FIELD", "detail report takes id only");
    }
    return [metrics.renderInspection(engine.state.repo.get(ident))];
  }
  if ("id" in fields) throw new InputError("BAD_FIELD", "summary/leaderboard report cannot take id");
  if (mode === "summary") return [metrics.buildSummary(engine.state.repo, engine.state.config)];
  const metric = asChoice(fields, "metric", search.METRICS);
  const top = asInt(fields, "top", 1, 100, false);
  const chosen = search.selectTop(
    engine.state.repo.all(), metric, top === undefined ? 100 : top, engine.state.config,
  );
  return metrics.renderLeaderboard(chosen, metric, engine.state.config);
}

function handleFilter(engine, fields) {
  const selected = search.filterPatterns(engine.state.repo, fields, engine.state.config);
  if (selected.length === 0) return ["NONE"];
  return selected.map((pattern) => search.renderFilterRow(pattern, engine.state.config));
}

function runStream(input) {
  const repo = createRegistry();
  const config = createConfig();
  const journal = createJournal();
  journal.start(repo, config);
  const engine = createEngine(repo, config, journal);
  const output = [];
  const lines = input.split(/\r?\n/);
  for (const raw of lines) {
    try {
      const request = parseLine(raw);
      if (request === null) continue;
      validateFields(request.verb, request.fields);
      if (request.verb === "EXIT" || request.verb === "QUIT") break;
      let rendered;
      if (request.verb === "FILTER") {
        rendered = handleFilter(engine, request.fields);
      } else if (request.verb === "REPORT") {
        rendered = handleReport(engine, request.fields);
      } else if (request.verb === "CONFIG") {
        rendered = engine.configure(request.fields);
      } else {
        rendered = engine[request.verb.toLowerCase()](request.fields);
      }
      for (const line of rendered) output.push(line);
    } catch (error) {
      output.push(error instanceof InputError ? "ERR " + error.code : "ERR INTERNAL");
    }
  }
  return output;
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  const output = runStream(input);
  if (output.length > 0) process.stdout.write(output.join("\n") + "\n");
  return 0;
}

if (require.main === module) main();

module.exports = { validateFields, handleReport, handleFilter, runStream, main };
