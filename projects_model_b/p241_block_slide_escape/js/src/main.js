"use strict";

const fs = require("fs");
const { MAX_RADIUS, MAX_TOP, MAX_UNDO } = require("./domain");
const { decodeIntMap, parseIntStrict, parseKv, parsePair, tokenizeLine } = require("./lexer");
const { renderReport, renderStateHeader } = require("./metrics");
const { createOperationEngine } = require("./ops");
const { cellType, nearBlocks, sortedBlocks, topBlocks } = require("./search");

const INIT_KEYS = ["w", "h", "start", "exit"];
const PLACE_KEYS = ["r", "c"];
const CELL_KEYS = ["r", "c"];
const NEAR_KEYS = ["r", "c", "radius", "k"];
const TOP_KEYS = ["k", "by"];

function error(code) {
  return ["ERR " + code];
}

function handleTokens(tokens, engine) {
  if (tokens.length === 0) return { lines: [], stop: false };
  const command = tokens[0].toUpperCase();
  const tail = tokens.slice(1);
  if (command === "EXIT" || command === "QUIT") {
    return { lines: ["BYE"], stop: true };
  }
  if (command === "INIT") {
    const params = parseKv(tail, INIT_KEYS, INIT_KEYS);
    if (params === null) return { lines: error("INIT_ARGS"), stop: false };
    const dims = decodeIntMap(params, ["w", "h"], 0, 2147483647);
    const start = parsePair(params.start);
    const exitPosition = parsePair(params.exit);
    if (dims === null || start === null || exitPosition === null) {
      return { lines: error("INIT_ARGS"), stop: false };
    }
    const reason = engine.initialize(dims.w, dims.h, start, exitPosition);
    if (reason !== null) return { lines: error(reason), stop: false };
    return {
      lines: ["OK INIT w=" + dims.w + " h=" + dims.h + " start=" + start[0] + "," +
        start[1] + " exit=" + exitPosition[0] + "," + exitPosition[1]],
      stop: false
    };
  }
  if (command === "PLACE") {
    const params = parseKv(tail, PLACE_KEYS, PLACE_KEYS);
    if (params === null) return { lines: error("PLACE_ARGS"), stop: false };
    const values = decodeIntMap(params, ["r", "c"], -2147483647, 2147483647);
    if (values === null) return { lines: error("PLACE_ARGS"), stop: false };
    const result = engine.place(values.r, values.c);
    if (result.reason !== null) return { lines: error(result.reason), stop: false };
    return {
      lines: ["OK PLACE id=" + result.blockId + " r=" + values.r + " c=" + values.c +
        " blocks=" + engine.getRegistry().count()],
      stop: false
    };
  }
  if (command === "MOVE") {
    const params = parseKv(tail, ["dir"], ["dir"]);
    if (params === null) return { lines: error("MOVE_ARGS"), stop: false };
    const result = engine.move(params.dir);
    if (result.reason !== null) return { lines: error(result.reason), stop: false };
    return {
      lines: ["OK MOVE r=" + result.move.row + " c=" + result.move.col + " shifted=" +
        result.move.shifted + " moves=" + engine.getBoard().moves + " status=" +
        engine.getBoard().status],
      stop: false
    };
  }
  if (command === "UNDO") {
    const params = tail.length > 0 ? parseKv(tail, ["n"]) : {};
    if (params === null) return { lines: error("UNDO_ARGS"), stop: false };
    let count = 1;
    if (Object.prototype.hasOwnProperty.call(params, "n")) {
      count = parseIntStrict(params.n, 1, MAX_UNDO);
      if (count === null) return { lines: error("UNDO_ARGS"), stop: false };
    }
    const result = engine.undo(count);
    if (result.reason !== null) return { lines: error(result.reason), stop: false };
    return {
      lines: ["OK UNDO reverted=" + result.actual + " moves=" + engine.getBoard().moves +
        " status=" + engine.getBoard().status],
      stop: false
    };
  }
  if (command === "STATE") {
    if (tail.length > 0) return { lines: error("SYNTAX"), stop: false };
    if (engine.getBoard() === null) return { lines: error("NO_INIT"), stop: false };
    const board = engine.getBoard();
    const blocks = sortedBlocks(engine.getRegistry());
    const lines = [renderStateHeader(board, blocks.length)];
    for (const item of blocks) {
      lines.push("BLOCK id=" + item[0] + " r=" + item[1] + " c=" + item[2]);
    }
    lines.push("END blocks=" + blocks.length);
    return { lines, stop: false };
  }
  if (command === "QUERY") return handleQuery(tail, engine);
  if (command === "REPORT") {
    if (tail.length > 0) return { lines: error("SYNTAX"), stop: false };
    if (engine.getBoard() === null) return { lines: error("NO_INIT"), stop: false };
    return {
      lines: renderReport(engine.getBoard(), engine.getJournal(), engine.getRegistry().count()),
      stop: false
    };
  }
  return { lines: error("UNKNOWN_CMD"), stop: false };
}

function handleQuery(tail, engine) {
  if (tail.length === 0) return { lines: error("QUERY_ARGS"), stop: false };
  if (engine.getBoard() === null) return { lines: error("NO_INIT"), stop: false };
  const mode = tail[0].toLowerCase();
  const rest = tail.slice(1);
  if (mode === "cell") {
    const params = parseKv(rest, CELL_KEYS, CELL_KEYS);
    if (params === null) return { lines: error("QUERY_ARGS"), stop: false };
    const values = decodeIntMap(params, ["r", "c"], -2147483647, 2147483647);
    if (values === null) return { lines: error("QUERY_ARGS"), stop: false };
    const kind = cellType(engine.getBoard(), engine.getRegistry(), values.r, values.c);
    return {
      lines: ["CELL r=" + values.r + " c=" + values.c + " type=" + kind],
      stop: false
    };
  }
  if (mode === "near") {
    const params = parseKv(rest, NEAR_KEYS, NEAR_KEYS);
    if (params === null) return { lines: error("QUERY_ARGS"), stop: false };
    const values = decodeIntMap(params, ["r", "c"], -2147483647, 2147483647);
    const radius = parseIntStrict(params.radius, 0, MAX_RADIUS);
    const limit = parseIntStrict(params.k, 1, MAX_TOP);
    if (values === null || radius === null || limit === null) {
      return { lines: error("QUERY_ARGS"), stop: false };
    }
    const board = engine.getBoard();
    if (values.r < 0 || values.r >= board.height || values.c < 0 || values.c >= board.width) {
      return { lines: error("QUERY_BOUNDS"), stop: false };
    }
    const found = nearBlocks(engine.getRegistry(), values.r, values.c, radius, limit);
    const lines = ["NEAR center=" + values.r + "," + values.c + " radius=" + radius +
      " count=" + found.length];
    for (const item of found) {
      lines.push("BLOCK id=" + item[1] + " r=" + item[2] + " c=" + item[3] +
        " d=" + item[0]);
    }
    lines.push("END count=" + found.length);
    return { lines, stop: false };
  }
  if (mode === "top") {
    const params = parseKv(rest, TOP_KEYS, TOP_KEYS);
    if (params === null) return { lines: error("QUERY_ARGS"), stop: false };
    const limit = parseIntStrict(params.k, 1, MAX_TOP);
    const key = params.by.toLowerCase();
    if (limit === null || (key !== "row" && key !== "col")) {
      return { lines: error("QUERY_ARGS"), stop: false };
    }
    const found = topBlocks(engine.getRegistry(), key, limit);
    const lines = ["TOP k=" + limit + " by=" + key + " count=" + found.length];
    for (const item of found) {
      lines.push("BLOCK id=" + item[0] + " r=" + item[1] + " c=" + item[2]);
    }
    lines.push("END count=" + found.length);
    return { lines, stop: false };
  }
  return { lines: error("QUERY_MODE"), stop: false };
}

function main() {
  const text = fs.readFileSync(0, "utf8");
  const engine = createOperationEngine();
  const output = [];
  for (const raw of text.split(/\r?\n/)) {
    const tokens = tokenizeLine(raw);
    if (tokens.length === 0) continue;
    const result = handleTokens(tokens, engine);
    for (const line of result.lines) output.push(line);
    if (result.stop) break;
  }
  if (output.length > 0) process.stdout.write(output.join("\n") + "\n");
  return 0;
}

if (require.main === module) {
  process.exitCode = main();
}

module.exports = { handleTokens, handleQuery };
