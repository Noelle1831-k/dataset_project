"use strict";
// Table-driven command router and stdin/stdout loop.
const fs = require("fs");
const lexer = require("./lexer");
const domain = require("./domain");
const { createEngine } = require("./ops");
const FILTER_KEYS = ["role", "min_skill", "max_salary", "max_load", "min_perf"];

function reportCommand(engine, token) {
  const allowed = ["mode", "id", "role", "min_skill", "max_salary", "max_load", "min_perf", "top", "metric"];
  if (!lexer.onlyKeys(token, allowed)) return { ok: false, code: "SYNTAX" };
  if (!Object.prototype.hasOwnProperty.call(token.kv, "mode")) return { ok: false, code: "ARG" };
  const mode = token.kv.mode;
  const extra = new Set(token.keys.filter((key) => key !== "mode"));
  if (mode === "summary") {
    if (extra.size > 0) return { ok: false, code: "SYNTAX" };
    return engine.report("summary", {});
  }
  if (mode === "employee") {
    if (extra.size !== 1 || !extra.has("id")) return { ok: false, code: "ARG" };
    const eid = lexer.asId(token.kv.id);
    if (eid === null) return { ok: false, code: "ARG" };
    return engine.report("employee", { id: eid });
  }
  if (mode === "filter") {
    const params = {};
    if (Object.prototype.hasOwnProperty.call(token.kv, "role")) {
      const role = lexer.asRole(token.kv.role);
      if (role === null) return { ok: false, code: "ARG" };
      params.role = role;
    }
    const ranges = [["min_skill", 0, 100], ["max_salary", 10, 1000], ["max_load", 0, 100], ["min_perf", 0, 100]];
    for (let i = 0; i < ranges.length; i += 1) {
      const key = ranges[i][0];
      if (Object.prototype.hasOwnProperty.call(token.kv, key)) {
        const value = lexer.asInt(token.kv[key], ranges[i][1], ranges[i][2]);
        if (value === null) return { ok: false, code: "RANGE" };
        params[key] = value;
      }
    }
    return engine.report("filter", params);
  }
  if (mode === "leader") {
    if (extra.size > 2 || Array.from(extra).some((key) => key !== "top" && key !== "metric")) {
      return { ok: false, code: "ARG" };
    }
    const top = Object.prototype.hasOwnProperty.call(token.kv, "top") ? lexer.asInt(token.kv.top, 1, 20) : 5;
    if (top === null) return { ok: false, code: "RANGE" };
    const metric = token.kv.metric !== undefined ? token.kv.metric : "skill";
    if (!domain.METRICS.includes(metric)) return { ok: false, code: "ARG" };
    return engine.report("leader", { top, metric });
  }
  return { ok: false, code: "ARG" };
}

function dispatch(engine, token) {
  const cmd = token.command;
  if (cmd === "INIT") {
    const allowed = ["budget", "capacity"];
    if (!lexer.onlyKeys(token, allowed)) return { ok: false, code: "SYNTAX" };
    if (!lexer.requireKeys(token, allowed)) return { ok: false, code: "ARG" };
    const budget = lexer.asInt(token.kv.budget, 100, 999999);
    const capacity = lexer.asInt(token.kv.capacity, 1, 500);
    if (budget === null || capacity === null) return { ok: false, code: "RANGE" };
    return engine.initialize(budget, capacity);
  }
  if (cmd === "HIRE") {
    const allowed = ["id", "role", "skill", "salary"];
    if (!lexer.onlyKeys(token, allowed)) return { ok: false, code: "SYNTAX" };
    if (!lexer.requireKeys(token, allowed)) return { ok: false, code: "ARG" };
    const eid = lexer.asId(token.kv.id);
    const role = lexer.asRole(token.kv.role);
    if (eid === null || role === null) return { ok: false, code: "ARG" };
    const skill = lexer.asInt(token.kv.skill, 0, 100);
    const salary = lexer.asInt(token.kv.salary, 10, 1000);
    if (skill === null || salary === null) return { ok: false, code: "RANGE" };
    return engine.hire(eid, role, skill, salary);
  }
  if (cmd === "TRAIN") {
    const allowed = ["id", "points"];
    if (!lexer.onlyKeys(token, allowed)) return { ok: false, code: "SYNTAX" };
    if (!lexer.requireKeys(token, allowed)) return { ok: false, code: "ARG" };
    const eid = lexer.asId(token.kv.id);
    const points = lexer.asInt(token.kv.points, 1, 20);
    if (eid === null) return { ok: false, code: "ARG" };
    if (points === null) return { ok: false, code: "RANGE" };
    return engine.train(eid, points);
  }
  if (cmd === "ASSIGN") {
    const allowed = ["id", "task", "load"];
    if (!lexer.onlyKeys(token, allowed)) return { ok: false, code: "SYNTAX" };
    if (!lexer.requireKeys(token, allowed)) return { ok: false, code: "ARG" };
    const eid = lexer.asId(token.kv.id);
    const task = lexer.asTask(token.kv.task);
    const load = lexer.asInt(token.kv.load, 0, 100);
    if (eid === null || task === null) return { ok: false, code: "ARG" };
    if (load === null) return { ok: false, code: "RANGE" };
    return engine.assign(eid, task, load);
  }
  if (cmd === "REVIEW") {
    const allowed = ["id", "rating"];
    if (!lexer.onlyKeys(token, allowed)) return { ok: false, code: "SYNTAX" };
    if (!lexer.requireKeys(token, allowed)) return { ok: false, code: "ARG" };
    const eid = lexer.asId(token.kv.id);
    const rating = lexer.asInt(token.kv.rating, 0, 100);
    if (eid === null) return { ok: false, code: "ARG" };
    if (rating === null) return { ok: false, code: "RANGE" };
    return engine.review(eid, rating);
  }
  if (cmd === "ROLLBACK") {
    const allowed = ["steps"];
    if (!lexer.onlyKeys(token, allowed)) return { ok: false, code: "SYNTAX" };
    if (!lexer.requireKeys(token, allowed)) return { ok: false, code: "ARG" };
    const steps = lexer.asInt(token.kv.steps, 1, 50);
    if (steps === null) return { ok: false, code: "RANGE" };
    return engine.rollback(steps);
  }
  if (cmd === "REPORT") return reportCommand(engine, token);
  return { ok: false, code: "SYNTAX" };
}

function run() {
  const engine = createEngine();
  const input = fs.readFileSync(0, "utf8");
  const rawLines = input.split(/\r?\n/);
  const output = [];
  for (let i = 0; i < rawLines.length; i += 1) {
    const parsed = lexer.splitLine(rawLines[i]);
    if (parsed === null) continue;
    if (parsed.error !== undefined) { output.push(parsed.error); continue; }
    if (parsed.command === "EXIT") {
      if (parsed.keys.length > 0) output.push("ERR SYNTAX");
      break;
    }
    let result;
    try {
      result = dispatch(engine, parsed);
    } catch (error) {
      result = { ok: false, code: "SYNTAX" };
    }
    if (result.ok) {
      result.lines.forEach((line) => output.push(line));
    } else {
      output.push(`ERR ${result.code}`);
    }
  }
  if (output.length > 0) process.stdout.write(output.join("\n") + "\n");
  return 0;
}

if (require.main === module) process.exitCode = run();
module.exports = { dispatch, reportCommand, run };
