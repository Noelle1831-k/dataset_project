"use strict";

const PARAM_KEYS = ["brightness", "contrast", "saturation"];
const EFFECTS = ["NONE", "BLUR", "SHARPEN"];
const EFFECT_ADJ = { NONE: 0, BLUR: -400, SHARPEN: 600 };
const EFFECT_GAIN = { NONE: 100, BLUR: 85, SHARPEN: 120 };
const SCORE_MIN = 0;
const SCORE_MAX = 10000;
const CHANNEL_MIN = 0;
const CHANNEL_MAX = 255;
const PARAM_MIN = -100;
const PARAM_MAX = 100;

function idiv(value, divisor) {
  // Truncating integer division toward zero, sign handled explicitly.
  if (value >= 0) {
    return Math.floor(value / divisor);
  }
  return -Math.floor(-value / divisor);
}

function clamp(value, low, high) {
  // Clamp an integer into an inclusive band.
  if (value < low) {
    return low;
  }
  if (value > high) {
    return high;
  }
  return value;
}

function scoreOf(preset) {
  // Basis-point quality score from the current parameters.
  let total = 5000;
  total += preset.brightness * 20;
  total += preset.contrast * 15;
  total += preset.saturation * 12;
  total += EFFECT_ADJ[preset.effect] !== undefined ? EFFECT_ADJ[preset.effect] : 0;
  return clamp(total, SCORE_MIN, SCORE_MAX);
}

function buildPreset(presetId, name) {
  // Construct a preset record with neutral defaults.
  return {
    id: presetId,
    name,
    brightness: 0,
    contrast: 0,
    saturation: 0,
    effect: "NONE",
    applies: 0,
    seq: 0,
  };
}

function validParam(key) {
  // True when the key addresses a signed numeric parameter.
  return PARAM_KEYS.includes(key);
}

function isValidEffect(effect) {
  // True when the effect token is part of the closed enum.
  return EFFECTS.includes(effect);
}

function transformPixel(preset, px) {
  // Apply brightness, contrast, saturation and effect as integer stages.
  let stage = idiv(px * (100 + preset.brightness), 100);
  stage = clamp(stage, CHANNEL_MIN, CHANNEL_MAX);
  stage = 128 + idiv((stage - 128) * (100 + preset.contrast), 100);
  stage = clamp(stage, CHANNEL_MIN, CHANNEL_MAX);
  stage = 128 + idiv((stage - 128) * (100 + preset.saturation), 100);
  stage = clamp(stage, CHANNEL_MIN, CHANNEL_MAX);
  const gain = EFFECT_GAIN[preset.effect] !== undefined ? EFFECT_GAIN[preset.effect] : 100;
  stage = 128 + idiv((stage - 128) * gain, 100);
  return clamp(stage, CHANNEL_MIN, CHANNEL_MAX);
}

function validId(token) {
  // Identifier guard: short ASCII alphanumeric with `_` or `-`.
  if (token === undefined || token === null || token.length === 0 || token.length > 24) {
    return false;
  }
  for (const ch of token) {
    if (/[A-Za-z]/.test(ch)) {
      continue;
    }
    if (/[0-9]/.test(ch) || ch === "_" || ch === "-") {
      continue;
    }
    return false;
  }
  return true;
}

function checkInvariants(preset) {
  // Return null when the record satisfies every domain invariant.
  if (preset.id === "") {
    return "BAD_VALUE";
  }
  for (const key of PARAM_KEYS) {
    if (preset[key] < PARAM_MIN || preset[key] > PARAM_MAX) {
      return "RANGE";
    }
  }
  if (!isValidEffect(preset.effect)) {
    return "BAD_VALUE";
  }
  if (preset.applies < 0) {
    return "RANGE";
  }
  return null;
}

module.exports = {
  PARAM_KEYS,
  EFFECTS,
  EFFECT_ADJ,
  EFFECT_GAIN,
  idiv,
  clamp,
  scoreOf,
  buildPreset,
  validParam,
  isValidEffect,
  transformPixel,
  validId,
  checkInvariants,
};
