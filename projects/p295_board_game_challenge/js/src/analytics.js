"use strict";

const { missionComplete } = require("./mutations");
const { clamp } = require("./parser");
const { maxCost, totalCost, visitedCount, cellCount } = require("./store");

const STATUS_ACTIVE = "ACTIVE";
const STATUS_COMPLETE = "COMPLETE";
const MAX_PROGRESS = 100;

function progressPercent(board) {
  if (board.placed <= 0) {
    return 0;
  }
  const raw = Math.floor((board.collected * 100) / board.placed);
  return clamp(raw, 0, MAX_PROGRESS);
}

function averageCost(board) {
  const cells = cellCount(board);
  if (cells <= 0) {
    return 0;
  }
  return Math.floor(totalCost(board) / cells);
}

function statusOf(board) {
  if (missionComplete(board)) {
    return STATUS_COMPLETE;
  }
  return STATUS_ACTIVE;
}

function statsLine(board) {
  const visited = visitedCount(board);
  const average = averageCost(board);
  const peak = maxCost(board);
  const progress = progressPercent(board);
  const status = statusOf(board);
  return "OK STATS turn=" + board.turn +
    " energy=" + board.energy +
    " score=" + board.score +
    " placed=" + board.placed +
    " collected=" + board.collected +
    " visited=" + visited +
    " avgcost=" + average +
    " maxcost=" + peak +
    " progress=" + progress +
    " status=" + status +
    " undos=" + board.undos;
}

module.exports = { progressPercent, averageCost, statusOf, statsLine };
