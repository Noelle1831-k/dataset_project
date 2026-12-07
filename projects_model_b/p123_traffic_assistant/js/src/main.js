"use strict";

const { createEngine } = require("./ops");
const { evaluateMetrics } = require("./metrics");
const { applyFilter, findRoute, renderRows } = require("./search");
const { decodeEnum, decodeName, splitFields } = require("./lexer");

function resolveRoute(engine, pairs) {
  const src = decodeName(pairs, "from", true);
  const dst = decodeName(pairs, "to", true);
  const pref = decodeEnum(pairs, "pref", ["FASTEST", "SAFEST", "BALANCED"], "FASTEST");
  const found = findRoute(engine.repo, src, dst, pref);
  if (found === null) {
    throw new Error("ERR NOROUTE");
  }
  return { ok: true, lines: ["ROUTE cost=" + found.cost + " hops=" + found.hops +
    " path=" + found.path.join(">")], stop: false };
}

function resolveFilter(engine, pairs) {
  const result = applyFilter(engine.repo, pairs);
  return { ok: true, lines: ["MATCH n=" + result.total].concat(renderRows(result.rows)), stop: false };
}

/** Table-driven router: every verb maps to one structured result object. */
function handleCommand(engine, verb, pairs) {
  switch (verb) {
    case "REGISTER":
      return { ok: true, lines: [engine.register(pairs)], stop: false };
    case "UPDATE":
      return { ok: true, lines: [engine.update(pairs)], stop: false };
    case "REMOVE":
      return { ok: true, lines: [engine.remove(pairs)], stop: false };
    case "INSPECT":
      return { ok: true, lines: [engine.inspect(pairs)], stop: false };
    case "ROLLBACK":
      return { ok: true, lines: [engine.rollback(pairs)], stop: false };
    case "FILTER":
      return resolveFilter(engine, pairs);
    case "ROUTE":
      return resolveRoute(engine, pairs);
    case "REPORT":
      if (Object.keys(pairs).length > 0) {
        throw new Error("ERR ARG");
      }
      return { ok: true, lines: evaluateMetrics(engine.repo), stop: false };
    default:
      throw new Error("ERR SYNTAX");
  }
}

function loop(source, sink) {
  const engine = createEngine();
  const lines = source.split("\n");
  for (let i = 0; i < lines.length; i += 1) {
    const text = lines[i].trim();
    if (text.length === 0) {
      continue;
    }
    const parsed = splitFields(text);
    if (parsed === null) {
      sink.push("ERR SYNTAX");
      continue;
    }
    if (parsed.verb === "EXIT" || parsed.verb === "QUIT") {
      if (Object.keys(parsed.pairs).length > 0) {
        sink.push("ERR ARG");
        continue;
      }
      break;
    }
    try {
      const result = handleCommand(engine, parsed.verb, parsed.pairs);
      result.lines.forEach((line) => sink.push(line));
      if (result.stop) {
        break;
      }
    } catch (err) {
      sink.push(err.message);
    }
  }
  return sink;
}

function main() {
  const source = require("fs").readFileSync(0, "utf8");
  const sink = loop(source, []);
  process.stdout.write(sink.length > 0 ? sink.join("\n") + "\n" : "");
  return 0;
}

if (require.main === module) {
  process.exit(main());
}

module.exports = { main, loop, handleCommand };
