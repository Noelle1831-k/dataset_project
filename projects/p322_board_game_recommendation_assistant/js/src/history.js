"use strict";

const parser = require("./parser");
const storeModule = require("./store");

const K_ADD = 1;
const K_DEL = 2;
const K_UPDATE = 3;
const K_PREF = 4;

const KIND_NAME = {
  1: "add",
  2: "del",
  3: "update",
  4: "pref",
};

function pushRecord(store, record) {
  if (store.hist.length >= storeModule.MAX_HISTORY) {
    store.hist.shift();
  }
  store.hist.push(record);
}

function restoreField(game, field, oldInt, oldStr) {
  if (field === parser.F_NAME) {
    game.name = oldStr;
  } else if (field === parser.F_MINP) {
    game.minp = oldInt;
  } else if (field === parser.F_MAXP) {
    game.maxp = oldInt;
  } else if (field === parser.F_DUR) {
    game.dur = oldInt;
  } else if (field === parser.F_CX) {
    game.cx = oldInt;
  } else if (field === parser.F_RATING) {
    game.rating = oldInt;
  } else if (field === parser.F_THEME) {
    game.theme = oldStr;
  }
}

function undoAdd(store, record) {
  storeModule.removeGame(store, record.id);
}

function undoDelete(store, record) {
  storeModule.insertGame(store, record.snapshot);
}

function undoUpdate(store, record) {
  const game = storeModule.findGame(store, record.id);
  if (game === undefined) {
    return false;
  }
  restoreField(game, record.field, record.oldInt, record.oldStr);
  return true;
}

function undoPref(store, record) {
  const prefs = store.prefs;
  const saved = record.oldPrefs;
  prefs.players = saved[0];
  prefs.dur = saved[1];
  prefs.cx = saved[2];
  prefs.theme = record.oldTheme;
  return true;
}

function cmdUndo(store) {
  if (store.hist.length === 0) {
    return ["ERR NO_HISTORY"];
  }
  const record = store.hist.pop();
  const kind = record.kind;
  if (kind === K_ADD) {
    undoAdd(store, record);
  } else if (kind === K_DEL) {
    undoDelete(store, record);
  } else if (kind === K_UPDATE) {
    undoUpdate(store, record);
  } else if (kind === K_PREF) {
    undoPref(store, record);
  }
  store.undos += 1;
  return ["OK UNDO " + KIND_NAME[kind]];
}

module.exports = {
  K_ADD,
  K_DEL,
  K_UPDATE,
  K_PREF,
  pushRecord,
  cmdUndo,
};
