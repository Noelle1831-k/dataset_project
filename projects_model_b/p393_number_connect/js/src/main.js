"use strict";
// Table-driven router and stdin -> stdout protocol loop.
const fs = require("fs");
const { splitLine, commandOf, arityOk, decodeArgs, parseInteger, inBounds } = require("./lexer");
const { STATUS } = require("./domain");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createOperations } = require("./ops");
const { selectWindow, topRanked } = require("./search");
const { summarize, renderRows } = require("./metrics");

function createCli() {
  const reg = createRegistry(0);
  const journal = createJournal();
  const ops = createOperations(reg, journal);

  const table = {
    INIT(tokens) {
      if (!arityOk(tokens, 2)) return { lines: [STATUS.BAD_ARG] };
      const cap = parseInteger(tokens[1]);
      if (!inBounds(cap, "cap")) return { lines: [STATUS.RANGE] };
      return ops.doInit(cap);
    },
    ADD(tokens) {
      if (!arityOk(tokens, 5)) return { lines: [STATUS.BAD_ARG] };
      const args = decodeArgs(tokens, ["id", "num", "pos", "pos"]);
      if (args === null) return { lines: [STATUS.RANGE] };
      return ops.doAdd(args[0], args[1], args[2], args[3]);
    },
    LINK(tokens) {
      if (!arityOk(tokens, 3)) return { lines: [STATUS.BAD_ARG] };
      const args = decodeArgs(tokens, ["id", "id"]);
      if (args === null) return { lines: [STATUS.RANGE] };
      return ops.doLink(args[0], args[1]);
    },
    UNDO(tokens) {
      if (!arityOk(tokens, 2)) return { lines: [STATUS.BAD_ARG] };
      const count = parseInteger(tokens[1]);
      if (!inBounds(count, "undo")) return { lines: [STATUS.RANGE] };
      return ops.doUndo(count);
    },
    FILTER(tokens) {
      if (!arityOk(tokens, 4)) return { lines: [STATUS.BAD_ARG] };
      const args = decodeArgs(tokens, ["num", "num", "minlen"]);
      if (args === null) return { lines: [STATUS.RANGE] };
      if (args[0] > args[1]) return { lines: [STATUS.RANGE] };
      const hits = selectWindow(reg.paths, args[0], args[1], args[2]);
      return { ok: true, lines: [`OK FILTER ${hits.length}`].concat(renderRows(hits)) };
    },
    RANK(tokens) {
      if (!arityOk(tokens, 2)) return { lines: [STATUS.BAD_ARG] };
      const k = parseInteger(tokens[1]);
      if (!inBounds(k, "k")) return { lines: [STATUS.RANGE] };
      if (!reg.paths.length) return { lines: [STATUS.EMPTY] };
      const top = topRanked(reg.paths, k);
      return { ok: true, lines: [`OK RANK ${top.length}`].concat(renderRows(top)) };
    },
    STATS(tokens) {
      if (!arityOk(tokens, 1)) return { lines: [STATUS.BAD_ARG] };
      const roll = summarize(reg.paths);
      const head = `OK STATS tiles=${reg.tiles.size} paths=${roll.paths} links=${reg.links}`;
      const tail = `mean=${roll.mean} median=${roll.median} p90=${roll.p90} best=${roll.best}`;
      return { ok: true, lines: [head, tail] };
    },
    INSPECT(tokens) {
      if (!arityOk(tokens, 2)) return { lines: [STATUS.BAD_ARG] };
      const tid = parseInteger(tokens[1]);
      if (!inBounds(tid, "id")) return { lines: [STATUS.RANGE] };
      return ops.doInspect(tid);
    },
  };

  function handle(tokens) {
    const word = commandOf(tokens);
    if (word === "EXIT" || word === "QUIT") return { lines: [], stop: true };
    const handler = table[word];
    if (!handler) return { lines: [STATUS.BAD_ARG], stop: false };
    const result = handler(tokens);
    return { ok: result.ok === true, lines: result.lines, stop: false };
  }

  return { handle, reg, journal };
}

function run() {
  const cli = createCli();
  const input = fs.readFileSync(0, "utf8");
  for (const raw of input.split("\n")) {
    const tokens = splitLine(raw);
    if (!tokens.length) continue;
    const result = cli.handle(tokens);
    for (const line of result.lines) console.log(line);
    if (result.stop) break;
  }
  return 0;
}

if (require.main === module) {
  run();
}

module.exports = { createCli, run };
