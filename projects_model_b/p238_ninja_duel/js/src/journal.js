"use strict";

const { JOURNAL_LIMIT } = require("./domain");
const { LexError } = require("./lexer");
const { restoreRegistry } = require("./registry");

function createJournal() {
  return { frames: [] };
}

function pushFrame(journal, label, state) {
  if (journal.frames.length >= JOURNAL_LIMIT) {
    journal.frames.shift();
  }
  journal.frames.push({ label: label, state: state });
}

function journalDepth(journal) {
  return journal.frames.length;
}

function frameLabels(journal) {
  return journal.frames.map(function (frame) {
    return frame.label;
  });
}

function rollback(registry, journal, count) {
  if (count <= 0) {
    throw new LexError("ARG");
  }
  if (count > journal.frames.length) {
    throw new LexError("LIMIT");
  }
  const state = journal.frames[journal.frames.length - count].state;
  journal.frames.splice(journal.frames.length - count, count);
  restoreRegistry(registry, state);
  return journal.frames.length;
}

module.exports = { createJournal, pushFrame, journalDepth, frameLabels, rollback };
