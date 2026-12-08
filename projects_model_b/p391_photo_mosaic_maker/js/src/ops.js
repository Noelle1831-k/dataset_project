// Stateful mosaic operations: registration, placement and undo.
const lexer = require("./lexer");
const { undoPlacements } = require("./journal");

function createEngine(registry, journal) {
  function registerTile(tokens) {
    if (tokens.length !== 6) {
      return ["ERR SYNTAX"];
    }
    const tid = tokens[1];
    if (!lexer.isIdent(tid)) {
      return ["ERR ARG"];
    }
    const spec = lexer.decodeTileArgs(tokens.slice(2));
    if (spec === undefined) {
      return ["ERR ARG"];
    }
    registry.putTile(tid, spec.r, spec.g, spec.b, spec.stock);
    return ["OK TILE tid=" + tid + " r=" + spec.r + " g=" + spec.g +
      " b=" + spec.b + " stock=" + spec.stock];
  }

  function createMosaicCommand(tokens) {
    if (tokens.length !== 5) {
      return ["ERR SYNTAX"];
    }
    const mid = tokens[1];
    if (!lexer.isIdent(mid)) {
      return ["ERR ARG"];
    }
    const grid = lexer.decodeGridArgs(tokens.slice(2, 4));
    if (grid === undefined) {
      return ["ERR ARG"];
    }
    const mode = lexer.decodeMode(tokens[4]);
    if (mode === undefined) {
      return ["ERR ARG"];
    }
    if (registry.mosaic(mid) !== undefined) {
      return ["ERR EXISTS"];
    }
    const mosaic = registry.addMosaic(mid, grid.cols, grid.rows, mode);
    return ["OK MOSAIC mid=" + mid + " cells=" + mosaic.cells.length +
      " mode=" + tokens[4]];
  }

  function placeTile(tokens) {
    if (tokens.length !== 4) {
      return ["ERR SYNTAX"];
    }
    const mid = tokens[1];
    const tid = tokens[3];
    if (!lexer.isIdent(mid) || !lexer.isIdent(tid)) {
      return ["ERR ARG"];
    }
    const cell = lexer.decodeUint(tokens[2]);
    if (cell === undefined) {
      return ["ERR ARG"];
    }
    const mosaic = registry.mosaic(mid);
    if (mosaic === undefined) {
      return ["ERR NO_MOSAIC"];
    }
    if (cell >= mosaic.cells.length) {
      return ["ERR NO_CELL"];
    }
    const tile = registry.tile(tid);
    if (tile === undefined) {
      return ["ERR NO_TILE"];
    }
    if (tile.stock <= 0) {
      return ["ERR NO_STOCK"];
    }
    const prev = mosaic.cells[cell];
    if (prev !== null) {
      registry.tile(prev).stock += 1;
    }
    tile.stock -= 1;
    mosaic.cells[cell] = tid;
    journal.record(mid, cell, prev, tid);
    return ["OK PLACE mid=" + mid + " cell=" + cell + " tid=" + tid +
      " stock_left=" + tile.stock];
  }

  function clearCell(tokens) {
    if (tokens.length !== 3) {
      return ["ERR SYNTAX"];
    }
    const mid = tokens[1];
    if (!lexer.isIdent(mid)) {
      return ["ERR ARG"];
    }
    const cell = lexer.decodeUint(tokens[2]);
    if (cell === undefined) {
      return ["ERR ARG"];
    }
    const mosaic = registry.mosaic(mid);
    if (mosaic === undefined) {
      return ["ERR NO_MOSAIC"];
    }
    if (cell >= mosaic.cells.length) {
      return ["ERR NO_CELL"];
    }
    const prev = mosaic.cells[cell];
    if (prev === null) {
      return ["ERR EMPTY"];
    }
    registry.tile(prev).stock += 1;
    mosaic.cells[cell] = null;
    journal.record(mid, cell, prev, null);
    return ["OK CLEAR mid=" + mid + " cell=" + cell];
  }

  function rollback(tokens) {
    if (tokens.length !== 3) {
      return ["ERR SYNTAX"];
    }
    const mid = tokens[1];
    if (!lexer.isIdent(mid)) {
      return ["ERR ARG"];
    }
    const k = lexer.decodeRollback(tokens.slice(1));
    if (k === undefined) {
      return ["ERR ARG"];
    }
    const mosaic = registry.mosaic(mid);
    if (mosaic === undefined) {
      return ["ERR NO_MOSAIC"];
    }
    if (journal.depth(mid) === 0) {
      return ["ERR EMPTY"];
    }
    const reverted = undoPlacements(journal, registry, mid, k);
    return ["OK ROLLBACK mid=" + mid + " reverted=" + reverted +
      " filled=" + registry.filledCount(mosaic)];
  }

  return {
    registerTile, createMosaic: createMosaicCommand, placeTile,
    clearCell, rollback,
  };
}

module.exports = { createEngine };
