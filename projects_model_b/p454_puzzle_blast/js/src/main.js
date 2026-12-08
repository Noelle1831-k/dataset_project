"use strict";

const fs = require("fs");
const lexer = require("./lexer");
const { levelFor } = require("./domain");
const ops = require("./ops");
const search = require("./search");
const metrics = require("./metrics");
const { createJournal } = require("./journal");

function decodeInit(tokens) {
  if (tokens.length !== 5) throw new lexer.ParseError("ERR ARGS");
  const values = tokens.slice(1).map(lexer.decodeInt);
  const [width, height, colors, seed] = values;
  lexer.requireRange(width, 4, 10);
  lexer.requireRange(height, 4, 10);
  lexer.requireRange(colors, 3, 5);
  lexer.requireRange(seed, 0, 2147483647);
  return { width, height, colors, seed };
}

function swapCommand(tokens, state, journal) {
  try {
    const coords = lexer.parseExact(tokens, 4, -2147483648, 2147483647);
    const result = ops.attemptSwap(state, coords, journal);
    if (!result.ok) return { ok: false, lines: [result.code], state };
    const line = "OK SWAP cleared=" + result.cleared + " cascades=" +
      result.cascades + " gain=" + result.gain + " score=" + result.score +
      " level=" + levelFor(result.score);
    return { ok: true, lines: [line], state };
  } catch (error) {
    if (!(error instanceof lexer.ParseError)) throw error;
    return { ok: false, lines: [error.code], state };
  }
}

function undoCommand(tokens, state, journal) {
  if (tokens.length !== 1) return { ok: false, lines: ["ERR ARGS"], state };
  const restored = ops.undo(state, journal);
  if (!restored) return { ok: false, lines: ["ERR NO_HISTORY"], state };
  return {
    ok: true,
    state: restored,
    lines: ["OK UNDO score=" + restored.score + " moves=" + restored.moves +
      " level=" + levelFor(restored.score)],
  };
}

function stateCommand(tokens, state) {
  if (tokens.length !== 1) return { ok: false, lines: ["ERR ARGS"], state };
  const lines = ["STATE score=" + state.score + " moves=" + state.moves +
    " level=" + levelFor(state.score) + " cells=" +
    state.width * state.height + " colors=" + state.colors + " rng=" + state.rng];
  for (let index = 0; index < state.board.length; index += 1) {
    lines.push("R" + index + " " + state.board[index].join(","));
  }
  return { ok: true, lines, state };
}

function queryCommand(tokens, state) {
  try {
    const parsed = lexer.parseQueryArgs(tokens);
    if (parsed.mode === "FILTER") {
      return { ok: true, lines: [search.filterColor(state, parsed.color)], state };
    }
    if (parsed.mode === "CELL") {
      return { ok: true, lines: [search.lookupCell(state, parsed.x, parsed.y)], state };
    }
    return { ok: true, lines: search.rankColors(state, parsed.limit), state };
  } catch (error) {
    if (!(error instanceof lexer.ParseError)) throw error;
    return { ok: false, lines: [error.code], state };
  }
}

function route(tokens, state, journal) {
  const command = tokens[0];
  if (command === "EXIT" || command === "QUIT") {
    return { ok: true, lines: [], stop: true, state };
  }
  if (command === "INIT") {
    try {
      const init = decodeInit(tokens);
      const fresh = ops.initialState(init.width, init.height, init.colors, init.seed);
      journal.clear();
      return {
        ok: true, stop: false, state: fresh,
        lines: ["OK INIT w=" + init.width + " h=" + init.height + " colors=" +
          init.colors + " seed=" + init.seed + " score=0 level=1"],
      };
    } catch (error) {
      if (!(error instanceof lexer.ParseError)) throw error;
      return { ok: false, lines: [error.code], stop: false, state };
    }
  }
  if (state === null) return { ok: false, lines: ["ERR STATE"], stop: false, state };
  if (command === "SWAP") return swapCommand(tokens, state, journal);
  if (command === "UNDO") return undoCommand(tokens, state, journal);
  if (command === "STATE") return stateCommand(tokens, state);
  if (command === "QUERY") return queryCommand(tokens, state);
  if (command === "REPORT") {
    if (tokens.length !== 1) return { ok: false, lines: ["ERR ARGS"], state };
    return { ok: true, lines: [metrics.buildReport(state)], state };
  }
  return { ok: false, lines: ["ERR CMD"], stop: false, state };
}

function run() {
  const journal = createJournal();
  let state = null;
  const input = fs.readFileSync(0, "utf8");
  for (const raw of input.split(/\r?\n/)) {
    const tokens = lexer.tokenize(raw);
    if (!tokens.length) continue;
    const outcome = route(tokens, state, journal);
    state = outcome.state;
    if (outcome.lines.length) process.stdout.write(outcome.lines.join("\n") + "\n");
    if (outcome.stop) break;
  }
  return 0;
}

process.exitCode = run();
