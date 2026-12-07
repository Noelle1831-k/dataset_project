"use strict";

const { pieceFit, pieceScore, pieceState } = require("./domain");

function summaryLines(registry) {
  const counts = { pending: 0, solved: 0, aligned: 0, twisted: 0, misplaced: 0 };
  let hints = 0;
  let moves = 0;
  let turns = 0;
  let score = 0;
  let placed = 0;
  for (const piece of registry.pieces.values()) {
    counts[pieceState(piece)] += 1;
    if (piece.slot > 0) placed += 1;
    hints += piece.hints;
    moves += piece.moves;
    turns += piece.turns;
    score += pieceScore(piece);
  }
  return [
    `SUMMARY pieces=${registry.size()} placed=${placed} solved=${counts.solved} ` +
      `aligned=${counts.aligned} twisted=${counts.twisted} misplaced=${counts.misplaced} ` +
      `hints=${hints} moves=${moves} turns=${turns} score=${score}`,
  ];
}

function pieceLine(piece) {
  return `PIECE id=${piece.id} cat=${piece.cat} target_slot=${piece.targetSlot} ` +
    `target_rot=${piece.targetRot} slot=${piece.slot} rot=${piece.rot} ` +
    `state=${pieceState(piece)} fit=${pieceFit(piece)} hints=${piece.hints} ` +
    `moves=${piece.moves} turns=${piece.turns} score=${pieceScore(piece)}`;
}

function rankLine(index, row) {
  const completion = Math.floor((row.solved * 10000) / row.pieces);
  return `RANK pos=${index} cat=${row.cat} pieces=${row.pieces} ` +
    `solved=${row.solved} score=${row.score} completion=${completion}`;
}

module.exports = { summaryLines, pieceLine, rankLine };
