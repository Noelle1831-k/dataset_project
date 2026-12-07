"use strict";

const parser = require("./parser");
const storeModule = require("./store");
const history = require("./history");

const MIN_PLAYERS = 1;
const MAX_PLAYERS = 20;
const MIN_DURATION = 5;
const MAX_DURATION = 600;
const MIN_COMPLEXITY = 1;
const MAX_COMPLEXITY = 5;
const MAX_RATING = 100;

function buildGame(tokens) {
  const gameId = tokens[1];
  if (!parser.isIdent(gameId)) {
    return "ERR BAD_ID";
  }
  const name = tokens[2];
  if (!parser.isWord(name, parser.MAX_NAME_LEN)) {
    return "ERR BAD_ARGS";
  }
  const theme = tokens[8];
  if (!parser.isWord(theme, parser.MAX_THEME_LEN)) {
    return "ERR BAD_ARGS";
  }
  const numbers = [];
  for (let position = 3; position < 8; position += 1) {
    const value = parser.parseIntStrict(tokens[position]);
    if (value === null) {
      return "ERR BAD_ARGS";
    }
    numbers.push(value);
  }
  const minp = numbers[0];
  const maxp = numbers[1];
  const dur = numbers[2];
  const cx = numbers[3];
  const rating = numbers[4];
  if (minp < MIN_PLAYERS || maxp > MAX_PLAYERS || minp > maxp) {
    return "ERR BAD_RANGE";
  }
  if (dur < MIN_DURATION || dur > MAX_DURATION) {
    return "ERR BAD_RANGE";
  }
  if (cx < MIN_COMPLEXITY || cx > MAX_COMPLEXITY) {
    return "ERR BAD_RANGE";
  }
  if (rating < 0 || rating > MAX_RATING) {
    return "ERR BAD_RANGE";
  }
  return {
    id: gameId,
    name: name,
    minp: minp,
    maxp: maxp,
    dur: dur,
    cx: cx,
    rating: rating,
    theme: theme,
  };
}

function cmdAdd(store, tokens) {
  if (tokens.length !== 9) {
    return ["ERR BAD_ARGS"];
  }
  const game = buildGame(tokens);
  if (typeof game === "string") {
    return [game];
  }
  if (storeModule.findGame(store, game.id) !== undefined) {
    return ["ERR DUP_ID"];
  }
  if (storeModule.gameCount(store) >= storeModule.MAX_GAMES) {
    return ["ERR FULL"];
  }
  storeModule.insertGame(store, game);
  history.pushRecord(store, { kind: history.K_ADD, id: game.id });
  store.adds += 1;
  return ["OK ADD " + game.id];
}

function cmdPref(store, tokens) {
  if (tokens.length !== 5) {
    return ["ERR BAD_ARGS"];
  }
  const numbers = [];
  for (let position = 1; position < 4; position += 1) {
    const value = parser.parseIntStrict(tokens[position]);
    if (value === null) {
      return ["ERR BAD_VALUE"];
    }
    numbers.push(value);
  }
  const players = numbers[0];
  const dur = numbers[1];
  const cx = numbers[2];
  const theme = tokens[4];
  if (players < MIN_PLAYERS || players > MAX_PLAYERS) {
    return ["ERR BAD_VALUE"];
  }
  if (dur < MIN_DURATION || dur > MAX_DURATION) {
    return ["ERR BAD_VALUE"];
  }
  if (cx < MIN_COMPLEXITY || cx > MAX_COMPLEXITY) {
    return ["ERR BAD_VALUE"];
  }
  if (!parser.isWord(theme, parser.MAX_THEME_LEN)) {
    return ["ERR BAD_VALUE"];
  }
  const prefs = store.prefs;
  history.pushRecord(store, {
    kind: history.K_PREF,
    oldPrefs: [prefs.players, prefs.dur, prefs.cx],
    oldTheme: prefs.theme,
  });
  prefs.players = players;
  prefs.dur = dur;
  prefs.cx = cx;
  prefs.theme = theme;
  return ["OK PREF " + players + " " + dur + " " + cx + " " + theme];
}

function numericOk(field, value, game) {
  if (field === parser.F_MINP) {
    return value >= MIN_PLAYERS && value <= MAX_PLAYERS && value <= game.maxp;
  }
  if (field === parser.F_MAXP) {
    return value >= MIN_PLAYERS && value <= MAX_PLAYERS && value >= game.minp;
  }
  if (field === parser.F_DUR) {
    return value >= MIN_DURATION && value <= MAX_DURATION;
  }
  if (field === parser.F_CX) {
    return value >= MIN_COMPLEXITY && value <= MAX_COMPLEXITY;
  }
  if (field === parser.F_RATING) {
    return value >= 0 && value <= MAX_RATING;
  }
  return false;
}

function cmdUpdate(store, tokens) {
  if (tokens.length !== 4) {
    return ["ERR BAD_ARGS"];
  }
  const game = storeModule.findGame(store, tokens[1]);
  if (game === undefined) {
    return ["ERR NO_GAME"];
  }
  const field = parser.fieldId(tokens[2]);
  if (field === 0) {
    return ["ERR BAD_FIELD"];
  }
  const raw = tokens[3];
  let oldInt = 0;
  let oldStr = "";
  let value = 0;
  if (field === parser.F_NAME) {
    if (!parser.isWord(raw, parser.MAX_NAME_LEN)) {
      return ["ERR BAD_VALUE"];
    }
    oldStr = game.name;
  } else if (field === parser.F_THEME) {
    if (!parser.isWord(raw, parser.MAX_THEME_LEN)) {
      return ["ERR BAD_VALUE"];
    }
    oldStr = game.theme;
  } else {
    value = parser.parseIntStrict(raw);
    if (value === null || !numericOk(field, value, game)) {
      return ["ERR BAD_VALUE"];
    }
    oldInt = game[tokens[2]];
  }
  history.pushRecord(store, {
    kind: history.K_UPDATE,
    id: game.id,
    field: field,
    oldInt: oldInt,
    oldStr: oldStr,
  });
  if (field === parser.F_NAME) {
    game.name = raw;
  } else if (field === parser.F_THEME) {
    game.theme = raw;
  } else {
    game[tokens[2]] = value;
  }
  return ["OK UPDATE " + game.id + " " + tokens[2] + " " + raw];
}

function cmdDel(store, tokens) {
  if (tokens.length !== 2) {
    return ["ERR BAD_ARGS"];
  }
  const game = storeModule.findGame(store, tokens[1]);
  if (game === undefined) {
    return ["ERR NO_GAME"];
  }
  const snapshot = storeModule.cloneGame(game);
  storeModule.removeGame(store, tokens[1]);
  history.pushRecord(store, {
    kind: history.K_DEL,
    id: snapshot.id,
    snapshot: snapshot,
  });
  return ["OK DEL " + snapshot.id];
}

module.exports = {
  buildGame,
  cmdAdd,
  cmdPref,
  cmdUpdate,
  cmdDel,
  numericOk,
};
