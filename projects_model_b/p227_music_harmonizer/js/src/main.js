"use strict";

const fs = require("fs");
const lexer = require("./lexer");
const domain = require("./domain");
const search = require("./search");
const metrics = require("./metrics");
const { createOperationEngine } = require("./ops");

function readNumber(args, name, low, high, required) {
  if (!(name in args)) {
    return required ? { value: undefined, error: "SYNTAX" } : { value: undefined, error: null };
  }
  return lexer.parseUint(args[name], low, high);
}

function readStyle(args, required) {
  if (!("style" in args)) {
    return required ? { value: undefined, error: "SYNTAX" } : { value: undefined, error: null };
  }
  const style = domain.normalizeStyle(args["style"]);
  return style === null ? { value: undefined, error: "VALUE" } : { value: style, error: null };
}

function readNotes(args, required) {
  if (!("notes" in args)) {
    return required ? { value: undefined, error: "SYNTAX" } : { value: undefined, error: null };
  }
  return lexer.parseNotes(args["notes"]);
}

function firstError(...results) {
  for (const result of results) {
    if (result.error !== null) return result.error;
  }
  return null;
}

function handleLoad(engine, args) {
  const argError = lexer.checkArgs(args, ["id", "key", "style", "level", "notes"]);
  if (argError !== null) return { ok: false, lines: [`ERR ${argError}`], stop: false };
  const required = ["id", "key", "style", "level", "notes"];
  if (!required.every((name) => name in args)) {
    return { ok: false, lines: ["ERR SYNTAX"], stop: false };
  }
  const id = lexer.parseId(args["id"]);
  const key = readNumber(args, "key", 0, 11, true);
  const style = readStyle(args, true);
  const level = readNumber(args, "level", 0, 100, true);
  const notes = readNotes(args, true);
  const error = firstError(id, key, style, level, notes);
  if (error !== null) return { ok: false, lines: [`ERR ${error}`], stop: false };
  const outcome = engine.load(id.value, key.value, style.value, level.value, notes.value);
  return { ...outcome, stop: false };
}

function handleHarmonize(engine, args) {
  const argError = lexer.checkArgs(args, ["id", "style", "level"]);
  if (argError !== null || !("id" in args)) {
    return { ok: false, lines: [`ERR ${argError === null ? "SYNTAX" : argError}`], stop: false };
  }
  const id = lexer.parseId(args["id"]);
  const level = readNumber(args, "level", 0, 100, false);
  const style = readStyle(args, false);
  const error = firstError(id, level, style);
  if (error !== null) return { ok: false, lines: [`ERR ${error}`], stop: false };
  const outcome = engine.harmonize(id.value, level.value, style.value);
  return { ...outcome, stop: false };
}

function handleUpdate(engine, args) {
  const argError = lexer.checkArgs(args, ["id", "key", "style", "level", "notes"]);
  if (argError !== null || !("id" in args)) {
    return { ok: false, lines: [`ERR ${argError === null ? "SYNTAX" : argError}`], stop: false };
  }
  if (!["key", "style", "level", "notes"].some((name) => name in args)) {
    return { ok: false, lines: ["ERR SYNTAX"], stop: false };
  }
  const id = lexer.parseId(args["id"]);
  const key = readNumber(args, "key", 0, 11, false);
  const style = readStyle(args, false);
  const level = readNumber(args, "level", 0, 100, false);
  const notes = readNotes(args, false);
  const error = firstError(id, key, style, level, notes);
  if (error !== null) return { ok: false, lines: [`ERR ${error}`], stop: false };
  const edits = {};
  if (key.value !== undefined) edits.key = key.value;
  if (style.value !== undefined) edits.style = style.value;
  if (level.value !== undefined) edits.level = level.value;
  if (notes.value !== undefined) edits.notes = notes.value;
  const outcome = engine.update(id.value, edits);
  return { ...outcome, stop: false };
}

function handleRemove(engine, args) {
  const argError = lexer.checkArgs(args, ["id"]);
  if (argError !== null || !("id" in args)) {
    return { ok: false, lines: [`ERR ${argError === null ? "SYNTAX" : argError}`], stop: false };
  }
  const id = lexer.parseId(args["id"]);
  if (id.error !== null) return { ok: false, lines: [`ERR ${id.error}`], stop: false };
  const outcome = engine.remove(id.value);
  return { ...outcome, stop: false };
}

function handleRollback(engine, args) {
  const argError = lexer.checkArgs(args, ["version"]);
  if (argError !== null || !("version" in args)) {
    return { ok: false, lines: [`ERR ${argError === null ? "SYNTAX" : argError}`], stop: false };
  }
  const version = lexer.parseUint(args["version"], 0, 100000);
  if (version.error !== null) return { ok: false, lines: [`ERR ${version.error}`], stop: false };
  const outcome = engine.rollback(version.value);
  return { ...outcome, stop: false };
}

function handleFilter(engine, args) {
  const argError = lexer.checkArgs(args, ["key", "style", "level_min", "level_max", "sort", "top"]);
  if (argError !== null) return { ok: false, lines: [`ERR ${argError}`], stop: false };
  const key = readNumber(args, "key", 0, 11, false);
  const style = readStyle(args, false);
  const low = readNumber(args, "level_min", 0, 100, false);
  const high = readNumber(args, "level_max", 0, 100, false);
  const top = readNumber(args, "top", 0, 100, false);
  const mode = args["sort"] === undefined ? "id" : args["sort"];
  if (!["id", "score", "level", "key"].includes(mode)) {
    return { ok: false, lines: ["ERR VALUE"], stop: false };
  }
  const error = firstError(key, style, low, high, top);
  if (error !== null) return { ok: false, lines: [`ERR ${error}`], stop: false };
  const filters = {};
  if (key.value !== undefined) filters.key = key.value;
  if (style.value !== undefined) filters.style = style.value;
  if (low.value !== undefined) filters.levelMin = low.value;
  if (high.value !== undefined) filters.levelMax = high.value;
  const result = search.filterTracks(engine.registry, filters, mode, top.value);
  if (result.error !== null) return { ok: false, lines: [`ERR ${result.error}`], stop: false };
  const lines = [`FILTER count=${result.tracks.length}`].concat(
    result.tracks.map((track) => metrics.renderTrack(track)));
  return { ok: true, lines, stop: false };
}

function handleReport(engine, args) {
  const argError = lexer.checkArgs(args, ["id"]);
  if (argError !== null) return { ok: false, lines: [`ERR ${argError}`], stop: false };
  const version = engine.journal.version();
  if (!("id" in args)) {
    return { ok: true, lines: [metrics.renderGlobal(engine.registry, version)], stop: false };
  }
  const id = lexer.parseId(args["id"]);
  if (id.error !== null) return { ok: false, lines: [`ERR ${id.error}`], stop: false };
  const track = engine.registry.get(id.value);
  if (track === undefined) return { ok: false, lines: ["ERR EMPTY"], stop: false };
  return { ok: true, lines: [metrics.renderReport(track, version)], stop: false };
}

function execute(engine, command, args) {
  if (command === "EXIT" || command === "QUIT") {
    if (Object.keys(args).length > 0) return { ok: false, lines: ["ERR SYNTAX"], stop: true };
    return { ok: true, lines: [], stop: true };
  }
  const handlers = {
    LOAD: handleLoad, HARMONIZE: handleHarmonize, UPDATE: handleUpdate,
    REMOVE: handleRemove, ROLLBACK: handleRollback, FILTER: handleFilter,
    REPORT: handleReport,
  };
  if (handlers[command] === undefined) {
    return { ok: false, lines: ["ERR UNKNOWN"], stop: false };
  }
  return handlers[command](engine, args);
}

function main() {
  const engine = createOperationEngine();
  const input = fs.readFileSync(0, "utf8").split(/\r?\n/);
  for (const line of input) {
    const parsed = lexer.parseLine(line);
    if (parsed.command === "") continue;
    if (parsed.error !== null) {
      process.stdout.write(`ERR ${parsed.error}\n`);
      continue;
    }
    const result = execute(engine, parsed.command, parsed.args);
    if (result.lines.length > 0) process.stdout.write(`${result.lines.join("\n")}\n`);
    if (result.stop) break;
  }
}

main();
