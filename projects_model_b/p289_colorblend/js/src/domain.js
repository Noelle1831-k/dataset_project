"use strict";

const {
  DIRECTIONS,
  LexFailure,
  parseColor,
  parseDirection,
  parseId,
} = require("./lexer");

function buildEntity(ident, color, opacity, position, direction) {
  const validId = parseId(ident);
  const validColor = parseColor(color);
  const validDirection = parseDirection(direction);
  if (!Number.isInteger(opacity) || !Number.isInteger(position) ||
      opacity < 0 || opacity > 10000 || position < 0 || position > 10000) {
    throw new LexFailure("RANGE");
  }
  return Object.freeze({
    ident: validId,
    color: validColor,
    opacity,
    position,
    direction: validDirection,
  });
}

function strength(entity) {
  return Math.floor((entity.opacity * (entity.position + 10000)) / 20000);
}

function withChanges(entity, changes) {
  const color = Object.prototype.hasOwnProperty.call(changes, "color")
    ? changes.color : entity.color;
  const opacity = Object.prototype.hasOwnProperty.call(changes, "opacity")
    ? changes.opacity : entity.opacity;
  const position = Object.prototype.hasOwnProperty.call(changes, "position")
    ? changes.position : entity.position;
  const direction = Object.prototype.hasOwnProperty.call(changes, "direction")
    ? changes.direction : entity.direction;
  return buildEntity(entity.ident, color, opacity, position, direction);
}

function sameEntity(left, right) {
  return left.ident === right.ident && left.color === right.color &&
    left.opacity === right.opacity && left.position === right.position &&
    left.direction === right.direction;
}

function directionRank(direction) {
  return DIRECTIONS.indexOf(direction);
}

module.exports = {
  buildEntity,
  strength,
  withChanges,
  sameEntity,
  directionRank,
};
