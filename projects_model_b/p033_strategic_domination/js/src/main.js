"use strict";
const fs = require("fs");
const { ParseError, tokenize } = require("./lexer");
const { createEngine } = require("./ops");
const { filterRows, rankRows } = require("./search");
const { renderRow, renderTerritory, renderRank, statsLine } = require("./metrics");
function dispatch(engine, verb, pairs) {
  const handlers = { INIT: engine.init, REGISTER: engine.register, UPDATE: engine.update,
    ADVANCE: engine.advance, REMOVE: engine.remove, ROLLBACK: engine.rollback };
  if (Object.prototype.hasOwnProperty.call(handlers, verb)) return [handlers[verb](pairs)];
  if (verb !== "REPORT") throw new ParseError("CMD");
  const scope = pairs.scope;
  const rest = Object.create(null);
  Object.keys(pairs).forEach((key) => { if (key !== "scope") rest[key] = pairs[key]; });
  if (scope === "state" && Object.keys(rest).length === 0) {
    return [`STATE name=${engine.name} round=${engine.round} count=${engine.registry.count()} history=${engine.historySize()}`];
  }
  if (scope === "inspect") {
    if (Object.keys(rest).some((key) => key !== "id") || !("id" in rest)) throw new ParseError("ARG");
    const item = engine.registry.get(rest.id);
    if (item === undefined) throw new ParseError("NOTFOUND");
    return [renderTerritory(item)];
  }
  if (scope === "filter") {
    const rows = filterRows(engine.registry.all(), rest);
    return [`FILTER count=${rows.length}`].concat(rows.map(renderRow));
  }
  if (scope === "rank") {
    const rows = rankRows(engine.registry.all(), rest);
    return [`RANK count=${rows.length}`].concat(rows.map((item, index) => renderRank(index + 1, item)));
  }
  if (scope === "stats" && Object.keys(rest).length === 0) return [statsLine(engine.registry.all())];
  throw new ParseError("ARG");
}
function main() {
  const engine = createEngine();
  const lines = fs.readFileSync(0, "utf8").split(/\r?\n/);
  for (const raw of lines) {
    if (!raw.trim()) continue;
    try {
      const parsed = tokenize(raw);
      if (parsed.verb === "EXIT" || parsed.verb === "QUIT") {
        if (Object.keys(parsed.pairs).length) throw new ParseError("ARG");
        break;
      }
      const output = dispatch(engine, parsed.verb, parsed.pairs);
      output.forEach((line) => console.log(line));
    } catch (error) {
      console.log(error instanceof ParseError ? `ERR ${error.code}` : "ERR INTERNAL");
    }
  }
}
main();
