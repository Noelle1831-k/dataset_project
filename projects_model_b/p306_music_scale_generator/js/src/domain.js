"use strict";

const { CommandError } = require("./lexer");

const NOTE_NAMES = ["C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B"];
const SCALES = Object.freeze({
  major: [0, 2, 4, 5, 7, 9, 11],
  minor: [0, 2, 3, 5, 7, 8, 10],
  dorian: [0, 2, 3, 5, 7, 9, 10],
  pentatonic: [0, 2, 4, 7, 9],
  blues: [0, 3, 5, 6, 7, 10],
  chromatic: [0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11]
});

function parseRoot(token) {
  if (/^[0-9]+$/.test(token)) {
    const pitch = parseInt(token, 10);
    if (pitch >= 0 && pitch <= 11) {
      return pitch;
    }
    throw new CommandError("RANGE");
  }
  const pitch = NOTE_NAMES.indexOf(token);
  if (pitch >= 0) {
    return pitch;
  }
  throw new CommandError("ARG");
}

function rootName(pitch) {
  if (pitch < 0 || pitch > 11) {
    throw new CommandError("RANGE");
  }
  return NOTE_NAMES[pitch];
}

function intervals(scale) {
  if (!Object.prototype.hasOwnProperty.call(SCALES, scale)) {
    throw new CommandError("ARG");
  }
  return SCALES[scale];
}

function notesFor(root, scale) {
  return intervals(scale).map((step) => (root + step) % 12);
}

function buildEntity(entityId, root, scale, tempo) {
  const recipe = intervals(scale);
  if (root < 0 || root > 11 || tempo < 40 || tempo > 240) {
    throw new CommandError("RANGE");
  }
  return Object.freeze({ id: entityId, root, scale, tempo, shift: 0, recipeLength: recipe.length });
}

function transpose(entity, semitones) {
  if (semitones < -24 || semitones > 24) {
    throw new CommandError("RANGE");
  }
  return Object.freeze({
    id: entity.id,
    root: ((entity.root + semitones) % 12 + 12) % 12,
    scale: entity.scale,
    tempo: entity.tempo,
    shift: entity.shift + semitones,
    recipeLength: entity.recipeLength
  });
}

function entityNotes(entity) {
  return notesFor(entity.root, entity.scale);
}

function entitySpan(entity) {
  const recipe = intervals(entity.scale);
  return recipe[recipe.length - 1] - recipe[0];
}

function entityScore(entity) {
  return entitySpan(entity) * 100 + entityNotes(entity).length * 10 + entity.tempo;
}

function validateEntity(entity) {
  if (!entity || !entity.id || entity.root < 0 || entity.root > 11) {
    return false;
  }
  if (!Object.prototype.hasOwnProperty.call(SCALES, entity.scale)) {
    return false;
  }
  if (entity.tempo < 40 || entity.tempo > 240) {
    return false;
  }
  return entityNotes(entity).length === intervals(entity.scale).length;
}

module.exports = {
  NOTE_NAMES,
  SCALES,
  parseRoot,
  rootName,
  intervals,
  notesFor,
  buildEntity,
  transpose,
  entityNotes,
  entitySpan,
  entityScore,
  validateEntity
};
