"use strict";

const fs = require("fs");
const {
  decodeInt, decodeLimit, decodeWord, isOrder, isSortKey, tokenize,
} = require("./lexer");
const { renderFilter, renderInspect, renderReport } = require("./metrics");
const { createEngine } = require("./ops");
const { selectClips } = require("./search");

function handleRegister(engine, tokens) {
  if (tokens.length !== 7) return ["ERR SYNTAX"];
  const id = decodeWord(tokens[1]);
  const source = decodeWord(tokens[2]);
  const values = tokens.slice(3).map(decodeInt);
  if (id === undefined || source === undefined ||
      values.some((value) => value === undefined)) {
    return ["ERR ARG"];
  }
  return engine.register(id, source, ...values);
}

function handleUpdate(engine, tokens) {
  if (tokens.length !== 6) return ["ERR SYNTAX"];
  const id = decodeWord(tokens[1]);
  const values = tokens.slice(2).map(decodeInt);
  if (id === undefined || values.some((value) => value === undefined)) {
    return ["ERR ARG"];
  }
  return engine.update(id, ...values);
}

function handleFilter(engine, tokens) {
  if (tokens.length !== 7) return ["ERR SYNTAX"];
  const source = tokens[1];
  if (source !== "*" && decodeWord(source) === undefined) return ["ERR ARG"];
  const minimum = decodeInt(tokens[2]);
  const maximum = decodeInt(tokens[3]);
  const limit = decodeLimit(tokens[6]);
  if (minimum === undefined || maximum === undefined || limit === undefined) {
    return ["ERR ARG"];
  }
  if (minimum < 0 || maximum < 0) return ["ERR ARG"];
  if (!isSortKey(tokens[4]) || !isOrder(tokens[5])) return ["ERR ARG"];
  if (minimum > maximum) return ["ERR RANGE"];
  const result = selectClips(
    engine.registry, source, minimum, maximum, tokens[4], tokens[5], limit
  );
  return renderFilter(result.total, result.rows);
}

function route(engine, tokens) {
  const command = tokens[0];
  if (command === "EXIT" || command === "QUIT") {
    return { lines: [], stop: true };
  }
  if (command === "REGISTER") {
    return { lines: handleRegister(engine, tokens), stop: false };
  }
  if (command === "UPDATE") {
    return { lines: handleUpdate(engine, tokens), stop: false };
  }
  if (command === "REMOVE") {
    if (tokens.length !== 2) return { lines: ["ERR SYNTAX"], stop: false };
    const id = decodeWord(tokens[1]);
    const lines = id === undefined ? ["ERR ARG"] : engine.remove(id);
    return { lines, stop: false };
  }
  if (command === "ROLLBACK") {
    if (tokens.length !== 2) return { lines: ["ERR SYNTAX"], stop: false };
    const revision = decodeInt(tokens[1]);
    const lines = revision === undefined ?
      ["ERR ARG"] : engine.rollback(revision);
    return { lines, stop: false };
  }
  if (command === "FILTER") {
    return { lines: handleFilter(engine, tokens), stop: false };
  }
  if (command === "REPORT") {
    if (tokens.length !== 1) return { lines: ["ERR SYNTAX"], stop: false };
    return {
      lines: renderReport(engine.registry.allClips()),
      stop: false,
    };
  }
  if (command === "INSPECT") {
    if (tokens.length !== 2) return { lines: ["ERR SYNTAX"], stop: false };
    const id = decodeWord(tokens[1]);
    if (id === undefined) return { lines: ["ERR ARG"], stop: false };
    const clip = engine.registry.get(id);
    if (clip === undefined) return { lines: ["ERR NOT_FOUND"], stop: false };
    return {
      lines: renderInspect(clip, engine.getRevision()),
      stop: false,
    };
  }
  return { lines: ["ERR UNKNOWN"], stop: false };
}

function run(input) {
  const engine = createEngine();
  for (const line of input.split("\n")) {
    const tokens = tokenize(line);
    if (tokens.length === 0) continue;
    const result = route(engine, tokens);
    for (const outputLine of result.lines) console.log(outputLine);
    if (result.stop) break;
  }
  return 0;
}

if (require.main === module) {
  run(fs.readFileSync(0, "utf8"));
}

module.exports = { handleRegister, handleUpdate, handleFilter, route, run };
