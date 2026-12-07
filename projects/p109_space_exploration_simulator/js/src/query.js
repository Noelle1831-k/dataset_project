"use strict";

// QUERY handlers: class filters, top-k slices and catalog listings.

const parser = require("./parser");
const ranking = require("./ranking");
const store = require("./store");

function queryShips(game, tokens) {
  let chosen;
  if (tokens.length === 2) {
    chosen = ranking.rankShips(game, Object.values(game.ships));
  } else if (tokens.length === 4) {
    const mode = parser.upper(tokens[2]);
    if (mode === "CLASS") {
      const cls = parser.classIndex(tokens[3]);
      if (cls < 0) {
        return ["ERR CLASS"];
      }
      chosen = ranking.rankShips(
        game,
        Object.values(game.ships).filter((ship) => ship.cls === cls)
      );
    } else if (mode === "TOP") {
      const limit = parser.parseStrictInt(tokens[3], 1, 100);
      if (limit === null) {
        return ["ERR LIMIT"];
      }
      chosen = ranking.topShips(game, Object.values(game.ships), limit);
    } else {
      return ["ERR SYNTAX"];
    }
  } else {
    return ["ERR SYNTAX"];
  }
  const lines = [];
  for (const ship of chosen) {
    const row = store.shipClass(ship.cls);
    lines.push(
      "SHIP " + ship.id + " " + row[0] + " " + ship.hull + " " + store.power(game, ship)
    );
  }
  lines.push("TOTAL " + chosen.length);
  return lines;
}

function queryColonies(game, tokens) {
  if (tokens.length !== 2) {
    return ["ERR SYNTAX"];
  }
  const chosen = ranking.rankColonies(game, Object.values(game.colonies));
  const lines = [];
  for (const colony of chosen) {
    const row = store.planet(colony.pid);
    lines.push(
      "COLONY " + colony.pid + " " + row[1] + " " + colony.pop + " " +
      ranking.colonyIncome(game, colony)
    );
  }
  lines.push("TOTAL " + chosen.length);
  return lines;
}

function queryPlanets(game, tokens) {
  if (tokens.length !== 2) {
    return ["ERR SYNTAX"];
  }
  const lines = [];
  for (const row of store.PLANETS) {
    const status = game.colonies[row[0]] !== undefined ? "COLONY" : "FREE";
    lines.push(
      "PLANET " + row[0] + " " + row[1] + " " + row[2] + " " + row[3] + " " + row[4] + " " + status
    );
  }
  lines.push("TOTAL " + store.PLANETS.length);
  return lines;
}

function queryTechs(game, tokens) {
  if (tokens.length !== 2) {
    return ["ERR SYNTAX"];
  }
  const rows = ranking.techRows(game);
  const lines = [];
  for (const row of rows) {
    lines.push("TECH " + row[0] + " " + row[1] + " " + row[2] + " " + row[3]);
  }
  lines.push("TOTAL " + rows.length);
  return lines;
}

function cmdQuery(game, tokens) {
  if (!game.ready) {
    return ["ERR STATE"];
  }
  if (tokens.length < 2) {
    return ["ERR SYNTAX"];
  }
  const kind = parser.upper(tokens[1]);
  if (kind === "SHIPS") {
    return queryShips(game, tokens);
  }
  if (kind === "COLONIES") {
    return queryColonies(game, tokens);
  }
  if (kind === "PLANETS") {
    return queryPlanets(game, tokens);
  }
  if (kind === "TECHS") {
    return queryTechs(game, tokens);
  }
  return ["ERR QUERY"];
}

module.exports = { cmdQuery };
