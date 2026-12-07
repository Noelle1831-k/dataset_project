"use strict";

const fs = require("fs");
const parser = require("./parser");
const store = require("./store");
const mutations = require("./mutations");
const history = require("./history");
const query = require("./query");
const ranking = require("./ranking");
const analytics = require("./analytics");

function fail(code, out) {
  out.push("ERR " + code);
}

function handleInit(board, tokens, out) {
  if (tokens.length !== 2) {
    fail(mutations.BAD_ARGS, out);
    return;
  }
  const code = store.loadPuzzle(board, tokens[1]);
  if (code !== mutations.OK) {
    fail(code, out);
    return;
  }
  history.clearHistory(board);
  const empties = store.CELLS - store.filledCount(board);
  out.push(`INIT ok givens=${board.givensCount} empties=${empties}`);
}

function handleSet(board, tokens, out) {
  if (!board.ready) {
    fail(mutations.NO_INIT, out);
    return;
  }
  if (tokens.length !== 4) {
    mutations.noteInvalid(board);
    fail(mutations.BAD_ARGS, out);
    return;
  }
  const row = parser.parseCoord(tokens[1]);
  const col = parser.parseCoord(tokens[2]);
  const symbol = parser.parseSymbol(tokens[3]);
  if (row === null || col === null || symbol === null) {
    mutations.noteInvalid(board);
    fail(mutations.BAD_ARGS, out);
    return;
  }
  const result = mutations.setCell(board, row, col, symbol);
  if (result.code !== mutations.OK) {
    fail(result.code, out);
    return;
  }
  history.record(board, row, col, result.previous, symbol, "set");
  out.push(`SET ${row} ${col} ${symbol}`);
}

function handleClear(board, tokens, out) {
  if (!board.ready) {
    fail(mutations.NO_INIT, out);
    return;
  }
  if (tokens.length !== 3) {
    mutations.noteInvalid(board);
    fail(mutations.BAD_ARGS, out);
    return;
  }
  const row = parser.parseCoord(tokens[1]);
  const col = parser.parseCoord(tokens[2]);
  if (row === null || col === null) {
    mutations.noteInvalid(board);
    fail(mutations.BAD_ARGS, out);
    return;
  }
  const result = mutations.clearCell(board, row, col);
  if (result.code !== mutations.OK) {
    fail(result.code, out);
    return;
  }
  history.record(board, row, col, result.previous, 0, "clear");
  out.push(`CLEAR ${row} ${col} ${result.previous}`);
}

function handleUndo(board, tokens, out) {
  if (!board.ready) {
    fail(mutations.NO_INIT, out);
    return;
  }
  if (tokens.length > 2) {
    mutations.noteInvalid(board);
    fail(mutations.BAD_ARGS, out);
    return;
  }
  let count = 1;
  if (tokens.length === 2) {
    count = parser.parseBounded(tokens[1], 1, 10000);
    if (count === null) {
      mutations.noteInvalid(board);
      fail(mutations.BAD_ARGS, out);
      return;
    }
  }
  const undone = history.undo(board, count);
  out.push(`UNDO ${undone}`);
}

function handleHint(board, tokens, out) {
  if (!board.ready) {
    fail(mutations.NO_INIT, out);
    return;
  }
  if (tokens.length !== 1) {
    mutations.noteInvalid(board);
    fail(mutations.BAD_ARGS, out);
    return;
  }
  if (query.isComplete(board)) {
    fail(mutations.COMPLETE, out);
    return;
  }
  const hint = ranking.bestHint(board);
  if (hint === null) {
    mutations.noteInvalid(board);
    fail(mutations.NO_SOLUTION, out);
    return;
  }
  const result = mutations.placeHint(board, hint.row, hint.col, hint.symbol);
  if (result.code !== mutations.OK) {
    fail(result.code, out);
    return;
  }
  history.record(board, hint.row, hint.col, result.previous, hint.symbol, "hint");
  out.push(`HINT ${hint.row} ${hint.col} ${hint.symbol}`);
}

function handleCheck(board, tokens, out) {
  if (!board.ready) {
    fail(mutations.NO_INIT, out);
    return;
  }
  if (tokens.length !== 1) {
    mutations.noteInvalid(board);
    fail(mutations.BAD_ARGS, out);
    return;
  }
  out.push(query.checkStatus(board));
}

function handleStats(board, tokens, out) {
  if (!board.ready) {
    fail(mutations.NO_INIT, out);
    return;
  }
  if (tokens.length !== 1) {
    mutations.noteInvalid(board);
    fail(mutations.BAD_ARGS, out);
    return;
  }
  out.push(analytics.statsLine(board));
}

function handle(board, tokens, out) {
  const command = parser.commandName(tokens);
  if (command === "QUIT") {
    return false;
  }
  if (command === "INIT") {
    handleInit(board, tokens, out);
  } else if (command === "SET") {
    handleSet(board, tokens, out);
  } else if (command === "CLEAR") {
    handleClear(board, tokens, out);
  } else if (command === "UNDO") {
    handleUndo(board, tokens, out);
  } else if (command === "HINT") {
    handleHint(board, tokens, out);
  } else if (command === "CHECK") {
    handleCheck(board, tokens, out);
  } else if (command === "STATS") {
    handleStats(board, tokens, out);
  } else {
    fail("UNKNOWN", out);
    if (board.ready) {
      board.invalid += 1;
    }
  }
  return true;
}

function main() {
  const board = store.newBoard();
  const out = [];
  const lines = fs.readFileSync(0, "utf8").split(/\r?\n/);
  for (const line of lines) {
    const tokens = parser.tokenize(line);
    if (tokens.length === 0) {
      continue;
    }
    if (!handle(board, tokens, out)) {
      break;
    }
  }
  if (out.length > 0) {
    console.log(out.join("\n"));
  }
}

main();
