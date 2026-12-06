"use strict";

const parser = require("./parser");
const storeMod = require("./store");

function fail(code) {
  const err = new Error(code);
  err.code = code;
  throw err;
}

function findGame(app, gid) {
  const game = app.store.find(gid);
  if (game === null) {
    fail("ERR NO_ID");
  }
  return game;
}

function addGame(app, argv) {
  if (argv.length !== 7) {
    fail("ERR SYNTAX");
  }
  const gid = parser.parsePositive(argv[1]);
  const team = parser.parseTeam(argv[2]);
  const goals = parser.parseNonNegative(argv[3]);
  const assists = parser.parseNonNegative(argv[4]);
  const shots = parser.parseNonNegative(argv[5]);
  const poss = parser.parsePercent(argv[6]);
  if (gid === null || team === null || goals === null) {
    fail("ERR ARG");
  }
  if (assists === null || shots === null || poss === null) {
    fail("ERR ARG");
  }
  if (app.store.has(gid)) {
    fail("ERR DUP_ID");
  }
  if (app.store.size() >= app.store.capacity) {
    fail("ERR ARG");
  }
  const game = new storeMod.Game(gid, team, goals, assists, shots, poss);
  app.store.insert(game);
  return ["add", game.clone(), 0];
}

function updateGame(app, argv) {
  if (argv.length !== 4) {
    fail("ERR SYNTAX");
  }
  const gid = parser.parsePositive(argv[1]);
  if (gid === null) {
    fail("ERR ARG");
  }
  const field = argv[2];
  if (!parser.isField(field)) {
    fail("ERR ARG");
  }
  const game = findGame(app, gid);
  const before = game.clone();
  if (field === "team") {
    const value = parser.parseTeam(argv[3]);
    if (value === null) {
      fail("ERR ARG");
    }
    game.team = value;
  } else {
    let value = null;
    if (field === "possession") {
      value = parser.parsePercent(argv[3]);
    } else {
      value = parser.parseNonNegative(argv[3]);
    }
    if (value === null) {
      fail("ERR ARG");
    }
    if (field === "goals") {
      game.goals = value;
    } else if (field === "assists") {
      game.assists = value;
    } else if (field === "shots") {
      game.shots = value;
    } else {
      game.possession = value;
    }
  }
  return ["update", before, 0];
}

function deleteGame(app, argv) {
  if (argv.length !== 2) {
    fail("ERR SYNTAX");
  }
  const gid = parser.parsePositive(argv[1]);
  if (gid === null) {
    fail("ERR ARG");
  }
  const removed = app.store.remove(gid);
  if (removed === null) {
    fail("ERR NO_ID");
  }
  return ["delete", removed, 0];
}

function scoreGoals(app, argv) {
  if (argv.length !== 3) {
    fail("ERR SYNTAX");
  }
  const gid = parser.parsePositive(argv[1]);
  const amount = parser.parsePositive(argv[2]);
  if (gid === null || amount === null) {
    fail("ERR ARG");
  }
  const game = findGame(app, gid);
  const before = game.clone();
  if (game.goals + amount > 1000000) {
    fail("ERR ARG");
  }
  game.goals += amount;
  return ["goal", before, amount];
}

function applyAdd(app, game) {
  if (app.store.has(game.gid)) {
    return false;
  }
  return app.store.insert(game.clone());
}

function applyGoal(app, game, amount) {
  const target = app.store.find(game.gid);
  if (target === null) {
    return false;
  }
  target.goals += amount;
  return true;
}

module.exports = { fail, findGame, addGame, updateGame, deleteGame, scoreGoals, applyAdd, applyGoal };
