#!/usr/bin/env node
"use strict";

const fs = require("fs");
const {
  ParseError,
  tokenize,
  parseInit,
  parseAdd,
  parsePlace,
  parseRotate,
  parseRemove,
  parseUndo,
  parseEmpty,
} = require("./parser");
const { Game } = require("./store");
const { stateLines, targetTotal } = require("./query");
const { addPiece, placePiece, rotatePiece, removePiece } = require("./mutations");
const { undoCount } = require("./history");
const { statsLines } = require("./analytics");

function execute(game, rawLine) {
  const tokens = tokenize(rawLine);
  if (tokens.length === 0) {
    return [];
  }
  const command = tokens[0].toUpperCase();
  const args = tokens.slice(1);
  try {
    if (command === "QUIT") {
      if (args.length > 0) {
        return ["ERR SYNTAX"];
      }
      return ["QUIT"];
    }
    if (command === "INIT") {
      const values = parseInit(args);
      game.reset(values.width, values.height, values.mask);
      return ["OK INIT w=" + values.width + " h=" + values.height +
        " target=" + targetTotal(game)];
    }
    if (!game.initialized) {
      return ["ERR STATE"];
    }
    if (command === "ADD") {
      const values = parseAdd(args);
      return [addPiece(game, values.id, values.kind, values.size)];
    }
    if (command === "PLACE") {
      const values = parsePlace(args);
      return [placePiece(game, values.id, values.x, values.y)];
    }
    if (command === "ROTATE") {
      return [rotatePiece(game, parseRotate(args))];
    }
    if (command === "REMOVE") {
      return [removePiece(game, parseRemove(args))];
    }
    if (command === "UNDO") {
      return [undoCount(game, parseUndo(args))];
    }
    if (command === "STATE") {
      parseEmpty(args);
      return stateLines(game);
    }
    if (command === "STATS") {
      parseEmpty(args);
      return statsLines(game);
    }
    return ["ERR UNKNOWN"];
  } catch (error) {
    if (error instanceof ParseError) {
      return [error.code];
    }
    return ["ERR ARG"];
  }
}

function main() {
  let data = "";
  try {
    data = fs.readFileSync(0, "utf8");
  } catch (error) {
    data = "";
  }
  const game = new Game();
  const lines = data.split(/\r?\n/);
  for (const rawLine of lines) {
    const output = execute(game, rawLine);
    for (const line of output) {
      if (line === "QUIT") {
        return;
      }
      console.log(line);
    }
  }
}

main();
