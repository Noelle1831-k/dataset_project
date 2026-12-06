"use strict";

const { aliveTargets, restore, snapshot } = require("./store");

const MAX_HISTORY = 64;

function createJournal() {
  return { frames: [] };
}

function record(journal, mission, verb) {
  journal.frames.push({ verb, snap: snapshot(mission) });
  if (journal.frames.length > MAX_HISTORY) {
    journal.frames.shift();
  }
}

function discard(journal) {
  journal.frames.pop();
}

function depth(journal) {
  return journal.frames.length;
}

function rollback(journal, mission) {
  if (journal.frames.length === 0) {
    return null;
  }
  const frame = journal.frames.pop();
  restore(mission, frame.snap);
  return frame.verb;
}

function undoLine(mission, verb) {
  return `OK UNDO cmd=${verb} pos=${mission.pos} energy=${mission.energy} score=${mission.score} targets=${aliveTargets(mission).length}`;
}

function historyLine(journal) {
  return `OK HISTORY depth=${depth(journal)} cap=${MAX_HISTORY}`;
}

module.exports = {
  MAX_HISTORY,
  createJournal,
  record,
  discard,
  depth,
  rollback,
  undoLine,
  historyLine,
};
