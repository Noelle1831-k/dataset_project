"use strict";

const fs = require("fs");
const lex = require("./lexer");
const metrics = require("./metrics");
const ops = require("./ops");

const SCHEMAS = {
  REGISTER: ["id", "path", "bytes", "files", "tier", "depth", "status"],
  UPDATE: ["id", "bytes", "files", "depth", "tier", "status"],
  REMOVE: ["id"],
  ROLLBACK: ["steps"],
  FILTER: ["tier", "status", "min_bytes", "max_bytes", "depth", "sort", "order", "limit"],
  REPORT: [],
  INSPECT: ["id"],
};

function dispatch(engine, cmd, pairs) {
  if (cmd === "REGISTER") return [engine.register(pairs)];
  if (cmd === "UPDATE") return [engine.update(pairs)];
  if (cmd === "REMOVE") return [engine.remove(pairs)];
  if (cmd === "ROLLBACK") return [engine.rollback(pairs)];
  if (cmd === "FILTER") return metrics.renderFilter(engine.registry, pairs);
  if (cmd === "REPORT") {
    return metrics.renderReport(engine.registry, ops.pressure(engine.registry.totalBytes()));
  }
  if (pairs.id === undefined) {
    throw new lex.ParseError("ARG_REQUIRED", "missing id");
  }
  return [metrics.renderInspect(engine.registry, lex.toId(pairs.id))];
}

function run(text, out) {
  const engine = ops.createEngine();
  for (const raw of text.split(/\r\n|\n|\r/)) {
    const line = raw.trim();
    if (line === "" || line.startsWith("#")) continue;
    try {
      const decoded = lex.tokenize(line);
      if (decoded.cmd === "EXIT" || decoded.cmd === "QUIT") break;
      const schema = SCHEMAS[decoded.cmd];
      if (schema === undefined) {
        throw new lex.ParseError("SYNTAX", "unknown command " + decoded.cmd);
      }
      const pairs = lex.parsePairs(decoded.tokens, schema);
      for (const resultLine of dispatch(engine, decoded.cmd, pairs)) {
        out(resultLine);
      }
    } catch (err) {
      const code = err instanceof lex.ParseError ? err.code : "INTERNAL";
      out("ERR " + code);
    }
  }
  return 0;
}

function main() {
  const text = fs.readFileSync(0, "utf8");
  const code = run(text, (line) => process.stdout.write(line + "\n"));
  process.exitCode = code;
}

main();
