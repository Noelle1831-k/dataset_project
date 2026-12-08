"use strict";

const { LexError, decodeInt } = require("./lexer");
const { applyField, buildCard } = require("./domain");

function createEngine(repository, journal) {
  let tick = 0;

  function register(args) {
    const card = buildCard(args);
    repository.add(card);
    journal.record("register", card.cardId, null);
    tick += 1;
    return [`OK REGISTER id=${card.cardId} tick=${tick}`];
  }

  function update(args) {
    if (args.length !== 3) {
      throw new LexError("SYNTAX");
    }
    const oldCard = repository.requireCard(args[0]);
    const changed = applyField(oldCard, args[1], args[2]);
    repository.replace(changed);
    journal.record("update", oldCard.cardId, oldCard);
    tick += 1;
    return [`OK UPDATE id=${oldCard.cardId} tick=${tick}`];
  }

  function remove(args) {
    if (args.length !== 1) {
      throw new LexError("SYNTAX");
    }
    const removed = repository.remove(args[0]);
    journal.record("remove", removed.cardId, removed);
    tick += 1;
    return [`OK REMOVE id=${removed.cardId} tick=${tick}`];
  }

  function applyUndo(entry) {
    if (entry.kind === "register") {
      repository.remove(entry.cardId);
    } else if (entry.kind === "update" && entry.card !== null) {
      repository.replace(entry.card);
    } else if (entry.kind === "remove" && entry.card !== null) {
      repository.add(entry.card);
    } else {
      throw new LexError("STATE");
    }
  }

  function rollback(args) {
    if (args.length !== 1) {
      throw new LexError("SYNTAX");
    }
    const steps = decodeInt(args[0], 1, 100000);
    if (journal.depth() === 0) {
      throw new LexError("EMPTY");
    }
    if (steps > journal.depth()) {
      throw new LexError("STATE");
    }
    for (const entry of journal.replay(steps)) {
      applyUndo(entry);
    }
    tick = Math.max(0, tick - steps);
    return [`OK ROLLBACK steps=${steps} tick=${tick}`];
  }

  return {
    repository,
    journal,
    register,
    update,
    remove,
    rollback,
    get tick() {
      return tick;
    },
  };
}

module.exports = { createEngine };
