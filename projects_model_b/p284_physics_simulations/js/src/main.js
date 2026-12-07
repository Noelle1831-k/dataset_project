"use strict";

// Command table, branch handlers and stdin-to-stdout protocol loop.
const fs = require("fs");
const lexer = require("./lexer");
const domain = require("./domain");
const opsModule = require("./ops");
const search = require("./search");
const metrics = require("./metrics");

function decodeBody(args) {
  const pairs = lexer.parsePairs(args);
  lexer.selectKeys(pairs, ["id"].concat(domain.FIELDS), ["id"].concat(domain.FIELDS));
  const ident = lexer.parseIdentifier(pairs.id);
  const values = domain.FIELDS.map((name) =>
    lexer.readScalar(pairs, name, domain.LIMITS[name][0], domain.LIMITS[name][1]));
  return domain.makeBody(ident, values[0], values[1], values[2], values[3]);
}

function handleRegister(args, engine) {
  const body = decodeBody(args);
  engine.register(body);
  return [metrics.renderBody("OK REGISTER", body)];
}

function handleUpdate(args, engine) {
  const pairs = lexer.parsePairs(args);
  lexer.selectKeys(pairs, ["id"].concat(domain.FIELDS), ["id"]);
  const ident = lexer.parseIdentifier(pairs.id);
  const changes = {};
  domain.FIELDS.forEach((name) => {
    if (Object.prototype.hasOwnProperty.call(pairs, name)) {
      changes[name] = lexer.readScalar(pairs, name, domain.LIMITS[name][0], domain.LIMITS[name][1]);
    }
  });
  const revised = engine.update(ident, changes);
  return [metrics.renderBody("OK UPDATE", revised)];
}

function handleRemove(args, engine) {
  const pairs = lexer.parsePairs(args);
  lexer.selectKeys(pairs, ["id"], ["id"]);
  const ident = lexer.parseIdentifier(pairs.id);
  engine.remove(ident);
  return ["OK REMOVE id=" + ident];
}

function handleStep(args, engine) {
  const pairs = lexer.parsePairs(args);
  lexer.selectKeys(pairs, ["ticks", "g"], ["ticks"]);
  const ticks = lexer.readScalar(pairs, "ticks", 1, 1000);
  const gravity = lexer.readScalar(pairs, "g", -1000, 1000, 0);
  const bodies = engine.step(ticks, gravity);
  return ["OK STEP ticks=" + ticks + " g=" + gravity +
    " bodies=" + bodies + " time=" + engine.getTime()];
}

function handleRollback(args, engine) {
  const pairs = lexer.parsePairs(args);
  lexer.selectKeys(pairs, ["n"], ["n"]);
  const count = lexer.readScalar(pairs, "n", 1, 64);
  const bodies = engine.rollback(count);
  return ["OK ROLLBACK n=" + count + " bodies=" + bodies +
    " time=" + engine.getTime() + " rev=" + engine.historySize()];
}

function buildFilterSpec(pairs) {
  const spec = {};
  Object.keys(search.FILTER_LIMITS).forEach((name) => {
    ["min", "max"].forEach((edge) => {
      const key = name + "_" + edge;
      if (Object.prototype.hasOwnProperty.call(pairs, key)) {
        const bounds = search.FILTER_LIMITS[name];
        spec[key] = lexer.readScalar(pairs, key, bounds[0], bounds[1]);
      }
    });
    if (spec[name + "_min"] !== undefined && spec[name + "_max"] !== undefined &&
        spec[name + "_min"] > spec[name + "_max"]) {
      throw domain.fail(domain.ST_BAD_ARG, "inverted range");
    }
  });
  return spec;
}

function handleFilter(args, engine) {
  const pairs = lexer.parsePairs(args);
  const allowed = [];
  Object.keys(search.FILTER_LIMITS).forEach((name) => {
    allowed.push(name + "_min", name + "_max");
  });
  allowed.push("sort", "desc", "limit");
  lexer.selectKeys(pairs, allowed, []);
  const spec = buildFilterSpec(pairs);
  const sortKey = lexer.readLiteral(pairs, "sort", search.SORT_KEYS, "id");
  const descending = lexer.readScalar(pairs, "desc", 0, 1, 0) === 1;
  const limit = lexer.readScalar(pairs, "limit", 0, domain.MAX_BODIES, domain.MAX_BODIES);
  const ranked = search.selectBodies(engine.registry.allBodies(), spec, sortKey, descending, limit);
  const lines = ["FILTER matched=" + ranked.matched + " returned=" + ranked.visible.length];
  ranked.visible.forEach((body) => lines.push(metrics.renderBody("ITEM", body)));
  return lines;
}

function handleReport(args, engine) {
  const pairs = lexer.parsePairs(args);
  lexer.selectKeys(pairs, ["id"], []);
  if (Object.prototype.hasOwnProperty.call(pairs, "id")) {
    const ident = lexer.parseIdentifier(pairs.id);
    return [metrics.renderBody("BODY", engine.registry.get(ident))];
  }
  const stats = metrics.evaluateMetrics(engine.registry.allBodies(),
    engine.getSteps(), engine.getTime());
  return [metrics.renderReport(stats)];
}

const HANDLERS = {
  REGISTER: handleRegister,
  UPDATE: handleUpdate,
  REMOVE: handleRemove,
  STEP: handleStep,
  ROLLBACK: handleRollback,
  FILTER: handleFilter,
  REPORT: handleReport,
};

function dispatch(command, args, engine) {
  const handler = HANDLERS[command];
  if (handler === undefined) {
    return { ok: false, code: "UNKNOWN_CMD" };
  }
  try {
    return { ok: true, lines: handler(args, engine) };
  } catch (error) {
    if (typeof error.code === "number") {
      return { ok: false, code: domain.resolveStatus(error.code) };
    }
    return { ok: false, code: error.code || "ARG" };
  }
}

function main() {
  const engine = opsModule.createEngine();
  const lines = fs.readFileSync(0, "utf8").split(/\r\n|\n|\r/);
  for (const raw of lines) {
    const tokens = lexer.tokenize(raw);
    if (tokens.length === 0) continue;
    const command = tokens[0].toUpperCase();
    if (command === "EXIT" || command === "QUIT") break;
    const result = dispatch(command, tokens.slice(1), engine);
    if (!result.ok) {
      process.stdout.write("ERR " + result.code + "\n");
    } else {
      result.lines.forEach((line) => process.stdout.write(line + "\n"));
    }
  }
}

main();
