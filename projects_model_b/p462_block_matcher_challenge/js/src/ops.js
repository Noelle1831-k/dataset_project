"use strict";

const { STATUS_ACTIVE, STATUS_WON, STATUS_LOST } = require("./domain");
const { createRepository } = require("./registry");
const { createJournal, buildEntry, renderLast } = require("./journal");
const { selectColorCells } = require("./search");
const { CliError, decodeFields, decodeInt, requireFields } = require("./lexer");

const INIT_KEYS = ["size", "colors", "moves", "target", "seed"];
const SWAP_KEYS = ["r1", "c1", "r2", "c2"];

function createOperationEngine() {
  const repository = createRepository();
  const journal = createJournal();

  function requireGame() {
    if (!repository.hasGame()) {
      throw new CliError("ERR NO_GAME");
    }
  }

  function initialize(tokens) {
    const fields = decodeFields(tokens.slice(1));
    const raw = requireFields(fields, INIT_KEYS);
    const size = decodeInt(raw[0], 3, 9);
    const colors = decodeInt(raw[1], 2, 6);
    const moves = decodeInt(raw[2], 1, 99);
    const target = decodeInt(raw[3], 1, 999);
    const seed = decodeInt(raw[4], 0, 65535);
    repository.reset(size, colors, moves, target, seed);
    journal.clear();
    return "OK INIT size=" + size + " colors=" + colors + " moves=" + moves +
      " target=" + target + " seed=" + seed;
  }

  function swap(tokens) {
    requireGame();
    if (repository.status !== STATUS_ACTIVE) {
      throw new CliError("ERR GAME_OVER");
    }
    const fields = decodeFields(tokens.slice(1));
    const raw = requireFields(fields, SWAP_KEYS);
    const values = raw.map((value) => decodeInt(value, 0, 99));
    const [r1, c1, r2, c2] = values;
    if (!repository.inBounds(r1, c1) || !repository.inBounds(r2, c2)) {
      throw new CliError("ERR BOUNDS");
    }
    if (!repository.adjacent(r1, c1, r2, c2)) {
      throw new CliError("ERR ADJACENCY");
    }

    const snapshot = repository.snapshot();
    const trial = repository.board.clone();
    trial.swap(r1, c1, r2, c2);
    if (trial.findMatches().size === 0) {
      throw new CliError("ERR NO_MATCH");
    }
    repository.adoptBoard(trial);
    const result = repository.board.resolve(true);
    repository.score += result.gain;
    repository.cleared += result.cleared;
    repository.maxCombo = Math.max(repository.maxCombo, result.combo);
    repository.movesLeft -= 1;
    if (repository.cleared >= repository.target) {
      repository.status = STATUS_WON;
    } else if (repository.movesLeft === 0) {
      repository.status = STATUS_LOST;
    } else {
      repository.status = STATUS_ACTIVE;
    }

    const turn = journal.count() + 1;
    const entry = buildEntry(
      turn, r1, c1, r2, c2, result.gain, result.combo, repository.score
    );
    journal.push(snapshot, entry);
    return "OK SWAP gain=" + result.gain + " combo=" + result.combo +
      " score=" + repository.score + " cleared=" + repository.cleared +
      " moves_left=" + repository.movesLeft + " status=" + repository.status;
  }

  function undo(tokens) {
    requireGame();
    if (tokens.length > 1) {
      throw new CliError("ERR ARGS");
    }
    if (!journal.canUndo()) {
      throw new CliError("ERR UNDO_EMPTY");
    }
    const popped = journal.pop();
    repository.restore(popped.state);
    return "OK UNDO moves_left=" + repository.movesLeft + " score=" +
      repository.score + " cleared=" + repository.cleared + " status=" +
      repository.status + " history=" + journal.count();
  }

  function filterColor(tokens) {
    requireGame();
    const fields = decodeFields(tokens.slice(1));
    const color = decodeInt(requireFields(fields, ["color"])[0], 0, 99);
    if (color >= repository.board.colors) {
      throw new CliError("ERR COLOR");
    }
    const cells = selectColorCells(repository, color);
    const body = cells.length === 0
      ? "-"
      : cells.map((cell) => cell[0] + "," + cell[1]).join(";");
    return "OK FILTER color=" + color + " count=" + cells.length + " cells=" + body;
  }

  function history(tokens) {
    requireGame();
    if (tokens.length > 1) {
      throw new CliError("ERR ARGS");
    }
    return "OK HISTORY count=" + journal.count() + " last=" +
      renderLast(journal.last());
  }

  return { repository, journal, initialize, swap, undo, filterColor, history };
}

module.exports = { createOperationEngine };
