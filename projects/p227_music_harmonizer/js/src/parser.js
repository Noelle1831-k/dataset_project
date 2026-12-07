const NOTE_NAMES = ["C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B"];
const MAJOR_STEPS = [0, 2, 4, 5, 7, 9, 11];
const MINOR_STEPS = [0, 2, 3, 5, 7, 8, 10];
const STYLE_NAMES = ["THIRD", "FIFTH", "SIXTH", "OCTAVE"];
const FIELD_NAMES = ["TEMPO", "LEVEL", "ROOT", "MODE"];

function tokenize(line) {
  const trimmed = line.trim();
  if (trimmed.length === 0) {
    return [];
  }
  return trimmed.split(/\s+/);
}

function parseInteger(text) {
  const match = /^([+-]?)([0-9]+)$/.exec(text);
  if (match === null) {
    return null;
  }
  const magnitude = Number(match[2]);
  if (magnitude > 1000000) {
    return null;
  }
  return match[1] === "-" ? -magnitude : magnitude;
}

function validId(text) {
  return /^[A-Za-z][A-Za-z0-9_-]{0,23}$/.test(text);
}

function parseRoot(text) {
  const index = NOTE_NAMES.indexOf(text);
  return index >= 0 ? index : null;
}

function parseMode(text) {
  if (text === "MAJOR") {
    return 0;
  }
  if (text === "MINOR") {
    return 1;
  }
  return null;
}

function parseStyle(text) {
  const index = STYLE_NAMES.indexOf(text);
  return index >= 0 ? index : null;
}

function parseField(text) {
  const index = FIELD_NAMES.indexOf(text);
  return index >= 0 ? index : null;
}

function rootName(root) {
  return NOTE_NAMES[root];
}

function modeName(mode) {
  return mode === 0 ? "MAJOR" : "MINOR";
}

function styleName(style) {
  return STYLE_NAMES[style];
}

function fieldName(field) {
  return FIELD_NAMES[field];
}

function scaleSteps(mode) {
  return mode === 0 ? MAJOR_STEPS : MINOR_STEPS;
}

function inScale(pitch, root, mode) {
  const steps = scaleSteps(mode);
  for (let index = 0; index < steps.length; index += 1) {
    if ((root + steps[index]) % 12 === pitch % 12) {
      return true;
    }
  }
  return false;
}

module.exports = {
  tokenize,
  parseInteger,
  validId,
  parseRoot,
  parseMode,
  parseStyle,
  parseField,
  rootName,
  modeName,
  styleName,
  fieldName,
  inScale,
};
