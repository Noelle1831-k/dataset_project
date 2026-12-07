"use strict";

const fs = require("fs");
const analytics = require("./analytics");
const history = require("./history");
const mutations = require("./mutations");
const parser = require("./parser");
const query = require("./query");
const ranking = require("./ranking");
const store = require("./store");

function handleInit(tokens) {
  if (tokens.length !== 4) {
    console.log("ERR ARGS");
    return null;
  }
  const width = parser.parseBounded(tokens[1], 1, 40);
  const height = parser.parseBounded(tokens[2], 1, 40);
  if (width === null || height === null) {
    console.log("ERR INT");
    return null;
  }
  const mask = parser.parseMask(tokens[3]);
  if (mask === null) {
    console.log("ERR MASK");
    return null;
  }
  const engine = store.createEngine(width, height, mask);
  console.log("OK INIT " + width + " " + height + " " + store.targetCount(engine));
  return engine;
}

function handlePiece(engine, tokens) {
  if (tokens.length !== 5) {
    console.log("ERR ARGS");
    return;
  }
  const pieceId = tokens[1];
  if (!parser.validId(pieceId)) {
    console.log("ERR ID");
    return;
  }
  const kind = parser.parseKind(tokens[2]);
  const rot = parser.parseBounded(tokens[3], 0, 3);
  const flip = parser.parseBounded(tokens[4], 0, 1);
  if (kind === null || rot === null || flip === null) {
    console.log("ERR PIECE");
    return;
  }
  const cells = store.orientCells(kind, rot, flip);
  const error = mutations.registerPiece(engine, pieceId, kind, rot, flip, cells);
  if (error !== null) {
    console.log("ERR " + error);
    return;
  }
  console.log("OK PIECE " + pieceId + " " + cells.length);
}

function handlePlace(engine, tokens) {
  if (tokens.length !== 4) {
    console.log("ERR ARGS");
    return;
  }
  const pieceId = tokens[1];
  if (!parser.validId(pieceId)) {
    console.log("ERR ID");
    return;
  }
  const anchorX = parser.parseIntStrict(tokens[2]);
  const anchorY = parser.parseIntStrict(tokens[3]);
  if (anchorX === null || anchorY === null) {
    console.log("ERR INT");
    return;
  }
  const result = mutations.placePiece(engine, pieceId, anchorX, anchorY);
  if (result.error !== null) {
    console.log("ERR " + result.error);
    return;
  }
  console.log("OK PLACE " + pieceId + " " + anchorX + " " + anchorY +
    " " + store.coveredCount(engine) + " " + store.targetCount(engine));
}

function handleUndo(engine, tokens) {
  if (tokens.length > 3) {
    console.log("ERR ARGS");
    return;
  }
  let steps = 1;
  if (tokens.length === 3) {
    steps = parser.parseIntStrict(tokens[2]);
    if (steps === null) {
      console.log("ERR ARGS");
      return;
    }
  }
  const left = history.undoSteps(engine, steps);
  if (left === null) {
    console.log("ERR UNDO");
    return;
  }
  console.log("OK UNDO " + steps + " " + left);
}

function handleQuery(engine, tokens) {
  if (tokens.length !== 5) {
    console.log("ERR ARGS");
    return;
  }
  const box = parser.parseRect(tokens, 1, engine.w, engine.h);
  if (box === null) {
    console.log("ERR RECT");
    return;
  }
  const result = query.scanRect(engine, box[0], box[1], box[2], box[3]);
  console.log("QUERY " + result.targets + " " + result.covered + " " +
    result.gaps + " " + result.free + " " + result.covBp);
}

function handleRank(engine, tokens) {
  if (tokens.length !== 2) {
    console.log("ERR ARGS");
    return;
  }
  const limit = parser.parseBounded(tokens[1], 1, 1000);
  if (limit === null) {
    console.log("ERR RANGE");
    return;
  }
  const result = ranking.rankCandidates(engine, limit);
  console.log("RANK " + result.rows.length + " " + result.candidates);
  for (let index = 0; index < result.rows.length; index += 1) {
    const row = result.rows[index];
    console.log("P " + row.id + " " + row.kind + " " + row.fits + " " +
      row.x + " " + row.y);
  }
}

function handleStats(engine, tokens) {
  if (tokens.length !== 1) {
    console.log("ERR ARGS");
    return;
  }
  console.log(analytics.formatStats(analytics.computeStats(engine)));
}

function run(input) {
  let engine = null;
  const lines = input.split("\n");
  for (let index = 0; index < lines.length; index += 1) {
    const tokens = parser.splitTokens(lines[index]);
    if (tokens.length === 0) {
      continue;
    }
    const command = tokens[0].toUpperCase();
    if (command === "QUIT") {
      break;
    }
    if (command === "INIT") {
      engine = handleInit(tokens);
      continue;
    }
    if (engine === null) {
      console.log("ERR STATE");
      continue;
    }
    if (command === "PIECE") {
      handlePiece(engine, tokens);
    } else if (command === "PLACE") {
      handlePlace(engine, tokens);
    } else if (command === "UNDO") {
      handleUndo(engine, tokens);
    } else if (command === "QUERY") {
      handleQuery(engine, tokens);
    } else if (command === "RANK") {
      handleRank(engine, tokens);
    } else if (command === "STATS") {
      handleStats(engine, tokens);
    } else {
      console.log("ERR CMD");
    }
  }
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  run(input);
}

main();
