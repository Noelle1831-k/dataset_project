"use strict";

// Stateful jigsaw operations, monotone policy checks and completion alerts.
const { fail } = require("./lexer");
const { makeBoard, boardStatus, STATUS_COMPLETE } = require("./domain");
const { renderBoard } = require("./metrics");

function createOperations(registry, journal) {
  function register(boardId, difficulty, pieces) {
    if (registry.get(boardId) !== null) fail("DUPLICATE");
    let board;
    try {
      board = makeBoard(boardId, difficulty, pieces);
    } catch (error) {
      if (error instanceof RangeError) fail("RANGE");
      throw error;
    }
    journal.capture(registry);
    registry.add(board);
    return [`OK REGISTER id=${boardId} pieces=${pieces} difficulty=${difficulty}`];
  }

  function update(boardId, fields) {
    const board = registry.get(boardId);
    if (board === null) fail("NOT_FOUND");
    if (fields.placed !== undefined && fields.placed > board.pieces) fail("RANGE");
    for (const key of Object.keys(fields)) {
      if (fields[key] < board[key]) fail("RANGE");
    }
    const wasComplete = boardStatus(board) === STATUS_COMPLETE;
    journal.capture(registry);
    for (const key of Object.keys(fields)) {
      board[key] = fields[key];
    }
    const lines = [renderBoard(board)];
    if (boardStatus(board) === STATUS_COMPLETE && !wasComplete) {
      lines.push(`ALERT id=${boardId} code=COMPLETE`);
    }
    return lines;
  }

  function remove(boardId) {
    if (registry.get(boardId) === null) fail("NOT_FOUND");
    journal.capture(registry);
    registry.remove(boardId);
    return [`OK REMOVE id=${boardId}`];
  }

  function rollback(steps) {
    const result = journal.rollback(registry, steps);
    if (!result.ok) fail(result.code);
    return [`OK ROLLBACK steps=${result.applied}`];
  }

  return { register, update, remove, rollback };
}

module.exports = { createOperations };
