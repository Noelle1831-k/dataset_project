"use strict";

const fs = require("fs");
const {
  parseCommand,
  parseInts,
  parseBest,
  inRange,
} = require("./parser");
const { createGame, snapshot } = require("./store");
const { applyMove } = require("./mutations");
const { record, undo } = require("./history");
const {
  queryRow,
  queryCol,
  queryCell,
  countColor,
  findColor,
} = require("./query");
const { bestMoves } = require("./ranking");
const { reportStats } = require("./analytics");

function error(code) {
  return ["ERR " + code];
}

function setup(args) {
  const values = parseInts(args, 4);
  if (values === null) {
    return { game: null, lines: error("INIT_ARGS") };
  }
  const [n, colors, moves, target] = values;
  if (!inRange(n, 3, 9) || !inRange(colors, 3, 6)) {
    return { game: null, lines: error("INIT_ARGS") };
  }
  if (!inRange(moves, 1, 200) || !inRange(target, 1, 100000)) {
    return { game: null, lines: error("INIT_ARGS") };
  }
  const game = createGame(n, colors, moves, target);
  return {
    game,
    lines: [
      "OK INIT n=" + n + " colors=" + colors + " moves=" + moves +
        " target=" + target,
    ],
  };
}

function move(game, args) {
  if (game === null) {
    return error("NO_GAME");
  }
  const values = parseInts(args, 4);
  if (values === null) {
    return error("ARGS");
  }
  const saved = snapshot(game);
  const result = applyMove(game, values[0], values[1], values[2], values[3]);
  if (result.code !== "OK") {
    return [result.code];
  }
  record(game, saved);
  const lines = [
    "MOVE ok score=" + game.score + " moves=" + game.moves +
      " cleared=" + result.info.blocks + " combo=" + result.info.combo,
  ];
  if (result.info.levelUp) {
    lines.push(
      "LEVEL level=" + game.level + " target=" + game.target +
        " moves=" + game.moves
    );
  }
  if (game.gameOver) {
    lines.push("OVER");
  }
  return lines;
}

function state(game) {
  if (game === null) {
    return error("NO_GAME");
  }
  const status = game.gameOver ? "OVER" : "PLAY";
  return [
    "STATE level=" + game.level + " score=" + game.score +
      " moves=" + game.moves + " target=" + game.target +
      " colors=" + game.colors + " n=" + game.n +
      " combo=" + game.lastCombo + " status=" + status,
  ];
}

function query(game, args) {
  if (game === null) {
    return error("NO_GAME");
  }
  if (args.length === 0) {
    return error("ARGS");
  }
  const kind = args[0].toUpperCase();
  const tail = args.slice(1);
  if (["ROW", "COL", "COUNT", "FIND"].includes(kind)) {
    const values = parseInts(tail, 1);
    if (values === null) {
      return error("ARGS");
    }
    const number = values[0];
    if (kind === "ROW") {
      const line = queryRow(game, number);
      return line === null ? error("BAD_CELL") : [line];
    }
    if (kind === "COL") {
      const line = queryCol(game, number);
      return line === null ? error("BAD_CELL") : [line];
    }
    if (kind === "COUNT") {
      const total = countColor(game, number);
      return total === null ? error("BAD_COLOR") : ["COUNT " + number + " " + total];
    }
    const found = findColor(game, number);
    if (found === null) {
      return error("BAD_COLOR");
    }
    return ["FIND " + number + " " + found.length].concat(found);
  }
  if (kind === "CELL") {
    const values = parseInts(tail, 2);
    if (values === null) {
      return error("ARGS");
    }
    const line = queryCell(game, values[0], values[1]);
    return line === null ? error("BAD_CELL") : [line];
  }
  return error("ARGS");
}

function best(game, args) {
  if (game === null) {
    return error("NO_GAME");
  }
  const limit = parseBest(args);
  if (limit === null) {
    return error("ARGS");
  }
  return bestMoves(game, limit);
}

function dispatch(game, verb, args) {
  if (verb === "INIT") {
    const result = setup(args);
    if (result.game === null) {
      return { game, lines: result.lines };
    }
    return result;
  }
  if (verb === "MOVE") {
    return { game, lines: move(game, args) };
  }
  if (verb === "UNDO") {
    if (game === null) {
      return { game, lines: error("NO_GAME") };
    }
    if (args.length !== 0) {
      return { game, lines: error("ARGS") };
    }
    const saved = undo(game);
    if (saved === null) {
      return { game, lines: error("NO_UNDO") };
    }
    return {
      game,
      lines: ["UNDO ok score=" + saved.score + " moves=" + saved.moves],
    };
  }
  if (verb === "STATE") {
    return { game, lines: state(game) };
  }
  if (verb === "QUERY") {
    return { game, lines: query(game, args) };
  }
  if (verb === "BEST") {
    return { game, lines: best(game, args) };
  }
  if (verb === "STATS") {
    if (game === null) {
      return { game, lines: error("NO_GAME") };
    }
    if (args.length !== 0) {
      return { game, lines: error("ARGS") };
    }
    return { game, lines: reportStats(game) };
  }
  return { game, lines: error("UNKNOWN") };
}

function run() {
  const text = fs.readFileSync(0, "utf8");
  const rows = text.split(/\r?\n/);
  let game = null;
  for (const raw of rows) {
    const command = parseCommand(raw);
    if (command.verb === "") {
      continue;
    }
    if (command.verb === "QUIT") {
      break;
    }
    const result = dispatch(game, command.verb, command.args);
    game = result.game;
    for (const line of result.lines) {
      console.log(line);
    }
  }
}

if (require.main === module) {
  run();
}

module.exports = { run, dispatch };
