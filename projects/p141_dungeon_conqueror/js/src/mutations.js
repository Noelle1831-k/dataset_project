"use strict";

const { parseInteger, inRange, validId } = require("./parser");
const { MAX_ENTITIES, makeEntity, findEntity } = require("./store");
const { pushHistory } = require("./history");

function addEntity(game, tokens) {
  if (!game.inited) {
    return ["ERR NO_INIT"];
  }
  if (tokens.length !== 8) {
    return ["ERR BAD_ARGS"];
  }
  const id = tokens[1];
  const kind = tokens[2];
  const values = [];
  for (let i = 3; i < tokens.length; i += 1) {
    const number = parseInteger(tokens[i]);
    if (number === null) {
      return ["ERR BAD_INT"];
    }
    values.push(number);
  }
  if (!validId(id)) {
    return ["ERR BAD_ID"];
  }
  if (findEntity(game, id) !== null) {
    return ["ERR DUP_ID"];
  }
  if (kind !== "M" && kind !== "T") {
    return ["ERR BAD_TYPE"];
  }
  const [x, y, hp, atk, gold] = values;
  if (!inRange(x, 0, game.width - 1) || !inRange(y, 0, game.height - 1)) {
    return ["ERR OUT_OF_BOUNDS"];
  }
  if (kind === "M") {
    if (hp < 1 || atk < 1 || gold < 0) {
      return ["ERR BAD_VALUE"];
    }
  } else if (hp !== 0 || atk !== 0 || gold < 1) {
    return ["ERR BAD_VALUE"];
  }
  if (game.entities.length >= MAX_ENTITIES) {
    return ["ERR CAPACITY"];
  }
  pushHistory(game);
  game.entities.push(makeEntity(id, kind, x, y, hp, atk, gold));
  return ["OK ADD " + id];
}

function moveHero(game, tokens) {
  if (!game.inited) {
    return ["ERR NO_INIT"];
  }
  if (tokens.length !== 2) {
    return ["ERR BAD_ARGS"];
  }
  const direction = tokens[1];
  if (direction !== "U" && direction !== "D" &&
      direction !== "L" && direction !== "R") {
    return ["ERR BAD_DIR"];
  }
  if (game.heroHp <= 0) {
    return ["ERR HERO_DEAD"];
  }
  pushHistory(game);
  if (direction === "U" && game.posY > 0) {
    game.posY -= 1;
  } else if (direction === "D" && game.posY < game.height - 1) {
    game.posY += 1;
  } else if (direction === "L" && game.posX > 0) {
    game.posX -= 1;
  } else if (direction === "R" && game.posX < game.width - 1) {
    game.posX += 1;
  }
  game.turns += 1;
  for (const entity of game.entities) {
    if (entity.alive && entity.kind === "T" &&
        entity.x === game.posX && entity.y === game.posY) {
      entity.alive = false;
      game.gold += entity.gold;
    }
  }
  return ["OK MOVE " + game.posX + " " + game.posY];
}

function attackMonster(game, tokens) {
  if (!game.inited) {
    return ["ERR NO_INIT"];
  }
  if (tokens.length !== 2) {
    return ["ERR BAD_ARGS"];
  }
  const id = tokens[1];
  if (!validId(id)) {
    return ["ERR BAD_ID"];
  }
  if (game.heroHp <= 0) {
    return ["ERR HERO_DEAD"];
  }
  const monster = findEntity(game, id);
  if (monster === null || !monster.alive) {
    return ["ERR NOT_FOUND"];
  }
  if (monster.kind !== "M") {
    return ["ERR NOT_MONSTER"];
  }
  const distance = Math.abs(monster.x - game.posX) + Math.abs(monster.y - game.posY);
  if (distance > 1) {
    return ["ERR NOT_ADJACENT"];
  }
  pushHistory(game);
  game.turns += 1;
  monster.hp -= game.heroAtk;
  if (monster.hp <= 0) {
    monster.hp = 0;
    monster.alive = false;
    game.kills += 1;
    game.gold += monster.gold;
    return ["OK ATTACK " + id + " KILL " + monster.gold];
  }
  game.heroHp -= monster.atk;
  if (game.heroHp <= 0) {
    game.heroHp = 0;
    return ["OK ATTACK " + id + " HIT " + monster.hp + " 0 DEAD"];
  }
  return ["OK ATTACK " + id + " HIT " + monster.hp + " " + game.heroHp];
}

module.exports = { addEntity, moveHero, attackMonster };
