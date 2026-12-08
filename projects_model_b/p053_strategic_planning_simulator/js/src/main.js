"use strict";

const fs = require("fs");
const { planStatus, scorePlan, validSector, validToken } = require("./domain");
const { LexError, decodeInt, parseArgs, parseLine } = require("./lexer");
const { renderScore, renderState, scoreRollup } = require("./metrics");
const { OpsError, createEngine } = require("./ops");
const { rankPlans, sortPlans } = require("./search");

function required(args, keys) {
  const actual = Object.keys(args);
  if (actual.length !== keys.length || keys.some((key) => !(key in args))) {
    throw new LexError("ARG");
  }
}

function parseInit(engine, args) {
  required(args, ["name", "budget", "target"]);
  if (!validToken(args.name, 16)) {
    throw new LexError("ARG");
  }
  const budget = decodeInt(args.budget, 0, 1000000);
  const target = decodeInt(args.target, 1, 1000);
  return engine.init(args.name, budget, target);
}

function parseRegister(engine, args) {
  required(args, ["id", "sector", "priority", "cost"]);
  if (!validToken(args.id, 12) || !validSector(args.sector)) {
    throw new LexError("ARG");
  }
  const priority = decodeInt(args.priority, 1, 5);
  const cost = decodeInt(args.cost, 1, 100000);
  return engine.register(args.id, args.sector, priority, cost);
}

function parseAct(engine, args) {
  required(args, ["id", "amount"]);
  if (!validToken(args.id, 12)) {
    throw new LexError("ARG");
  }
  return engine.act(args.id, decodeInt(args.amount, 1, 1000000));
}

function parseUndo(engine, args) {
  const steps = "steps" in args ? decodeInt(args.steps, 1, 1000) : 1;
  return engine.undo(steps);
}

function evaluate(engine, args) {
  if (!engine.state.initialized) {
    throw new OpsError("STATE");
  }
  let selected = engine.registry.ordered();
  if ("id" in args) {
    if (!validToken(args.id, 12)) {
      throw new LexError("ARG");
    }
    const plan = engine.registry.get(args.id);
    if (plan === null) {
      throw new OpsError("NOT_FOUND");
    }
    selected = [plan];
  }
  const [mean, middle, high] = scoreRollup(selected);
  const done = selected.filter((plan) => planStatus(plan) === "complete").length;
  const victory = engine.registry.completedCount() >= engine.state.target ? 1 : 0;
  const lines = [`EVAL count=${selected.length} done=${done} target=${engine.state.target} ` +
    `victory=${victory} mean=${mean} median=${middle} p90=${high}`];
  const ranked = sortPlans(selected, "score");
  ranked.forEach((plan) => lines.push(renderScore(plan)));
  return lines;
}

function query(engine, args) {
  if (!engine.state.initialized) {
    throw new OpsError("STATE");
  }
  const sector = "sector" in args ? args.sector : undefined;
  if (sector !== undefined && !validSector(sector)) {
    throw new LexError("ARG");
  }
  const minimum = "min_score" in args ? decodeInt(args.min_score, 0, 10000) : 0;
  const mode = "sort" in args ? args.sort : "score";
  if (mode !== "score" && mode !== "progress" && mode !== "id") {
    throw new LexError("ARG");
  }
  const limit = "top" in args ? decodeInt(args.top, 1, 100) : 100;
  const result = rankPlans(engine.registry.ordered(), sector, minimum, mode, limit);
  const lines = [`QUERY matched=${result.matched.length} shown=${result.shown.length} ` +
    `sort=${mode} top=${limit}`];
  result.shown.forEach((plan, index) => {
    lines.push(`RESULT rank=${index + 1} id=${plan.pid} score=${scorePlan(plan)} ` +
      `progress=${plan.progress} status=${planStatus(plan)}`);
  });
  return lines;
}

function describe(engine, args) {
  if (Object.keys(args).length > 0) {
    throw new LexError("ARG");
  }
  if (!engine.state.initialized) {
    throw new OpsError("STATE");
  }
  const lines = [`STATE name=${engine.state.name} turn=${engine.state.turn} ` +
    `budget=${engine.state.budget} target=${engine.state.target} ` +
    `plans=${engine.registry.size()} done=${engine.registry.completedCount()}`];
  engine.registry.ordered().forEach((plan) => lines.push(renderState(plan)));
  return lines;
}

function dispatch(engine, command, parts) {
  if (command === "INIT") {
    return [parseInit(engine, parseArgs(parts, ["name", "budget", "target"]))];
  }
  if (command === "REGISTER") {
    return [parseRegister(engine, parseArgs(parts, ["id", "sector", "priority", "cost"]))];
  }
  if (command === "ACT") {
    return [parseAct(engine, parseArgs(parts, ["id", "amount"]))];
  }
  if (command === "UNDO") {
    return [parseUndo(engine, parseArgs(parts, ["steps"]))];
  }
  if (command === "EVAL") {
    return evaluate(engine, parseArgs(parts, ["id"]));
  }
  if (command === "QUERY") {
    return query(engine, parseArgs(parts, ["sector", "min_score", "sort", "top"]));
  }
  if (command === "STATE") {
    return describe(engine, parseArgs(parts, []));
  }
  throw new LexError("UNKNOWN");
}

function run(input) {
  const engine = createEngine();
  const output = [];
  const lines = input.split(/\r?\n/);
  for (const raw of lines) {
    try {
      const parsed = parseLine(raw);
      if (parsed === null) {
        continue;
      }
      if (parsed.command === "EXIT" || parsed.command === "QUIT") {
        if (parsed.parts.length > 0) {
          throw new LexError("ARG");
        }
        break;
      }
      output.push(...dispatch(engine, parsed.command, parsed.parts));
    } catch (error) {
      if (error instanceof LexError || error instanceof OpsError) {
        output.push(`ERR ${error.code}`);
      } else {
        output.push("ERR SYNTAX");
      }
    }
  }
  if (output.length > 0) {
    process.stdout.write(`${output.join("\n")}\n`);
  }
  return 0;
}

if (require.main === module) {
  run(fs.readFileSync(0, "utf8"));
}

module.exports = { required, run };
