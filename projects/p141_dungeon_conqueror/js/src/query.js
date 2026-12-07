"use strict";

const { parseInteger, validId, inRange } = require("./parser");
const { findEntity, sortedEntities } = require("./store");
const { topMonsters } = require("./ranking");

function formatEntity(entity) {
  return "ENTITY " + entity.id + " " + entity.kind + " " + entity.x + " " +
    entity.y + " " + entity.hp + " " + entity.atk + " " + entity.gold;
}

function emitEntities(entities) {
  const lines = entities.map(formatEntity);
  lines.push("END " + entities.length);
  return lines;
}

function runQuery(game, tokens) {
  if (!game.inited) {
    return ["ERR NO_INIT"];
  }
  if (tokens.length < 2) {
    return ["ERR BAD_ARGS"];
  }
  const mode = tokens[1];
  if (mode === "ALL" || mode === "MONSTERS" || mode === "TREASURES") {
    if (tokens.length !== 2) {
      return ["ERR BAD_ARGS"];
    }
    let kind = null;
    if (mode === "MONSTERS") {
      kind = "M";
    } else if (mode === "TREASURES") {
      kind = "T";
    }
    return emitEntities(sortedEntities(game, kind, true));
  }
  if (mode === "ID") {
    if (tokens.length !== 3) {
      return ["ERR BAD_ARGS"];
    }
    if (!validId(tokens[2])) {
      return ["ERR BAD_ID"];
    }
    const entity = findEntity(game, tokens[2]);
    if (entity === null || !entity.alive) {
      return ["END 0"];
    }
    return emitEntities([entity]);
  }
  if (mode === "RANGE") {
    if (tokens.length !== 6) {
      return ["ERR BAD_ARGS"];
    }
    const values = [];
    for (let i = 2; i < tokens.length; i += 1) {
      const number = parseInteger(tokens[i]);
      if (number === null) {
        return ["ERR BAD_INT"];
      }
      values.push(number);
    }
    const [x1, y1, x2, y2] = values;
    if (!inRange(x1, 0, game.width - 1) || !inRange(x2, 0, game.width - 1)) {
      return ["ERR BAD_RANGE"];
    }
    if (!inRange(y1, 0, game.height - 1) || !inRange(y2, 0, game.height - 1)) {
      return ["ERR BAD_RANGE"];
    }
    if (x1 > x2 || y1 > y2) {
      return ["ERR BAD_RANGE"];
    }
    const chosen = [];
    for (const entity of sortedEntities(game, null, true)) {
      if (x1 <= entity.x && entity.x <= x2 &&
          y1 <= entity.y && entity.y <= y2) {
        chosen.push(entity);
      }
    }
    return emitEntities(chosen);
  }
  if (mode === "RANK") {
    if (tokens.length !== 3) {
      return ["ERR BAD_ARGS"];
    }
    const amount = parseInteger(tokens[2]);
    if (amount === null) {
      return ["ERR BAD_INT"];
    }
    if (!inRange(amount, 1, 100)) {
      return ["ERR BAD_COUNT"];
    }
    return topMonsters(game, amount);
  }
  return ["ERR BAD_MODE"];
}

module.exports = { formatEntity, emitEntities, runQuery };
