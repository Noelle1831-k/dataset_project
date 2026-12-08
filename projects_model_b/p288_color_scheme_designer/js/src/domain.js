"use strict";

const ROLES = ["primary", "accent", "neutral", "background", "text"];
const ROLE_BONUS = { primary: 200, accent: 150, neutral: 100, background: 50, text: 0 };

function channelValues(hexCode) {
  return [
    parseInt(hexCode.slice(1, 3), 16),
    parseInt(hexCode.slice(3, 5), 16),
    parseInt(hexCode.slice(5, 7), 16),
  ];
}

function luminance(red, green, blue) {
  const weighted = 2126 * red + 7152 * green + 722 * blue;
  return Math.floor(weighted / 255);
}

function harmonyScore(lum, role) {
  return 10000 - Math.abs(lum - 5000) + ROLE_BONUS[role];
}

function createColor(ident, hexCode, role) {
  const [red, green, blue] = channelValues(hexCode);
  const lum = luminance(red, green, blue);
  return {
    ident,
    hexCode,
    role,
    red,
    green,
    blue,
    lum,
    score: harmonyScore(lum, role),
  };
}

function renderColor(color) {
  return `ROW id=${color.ident} hex=${color.hexCode} role=${color.role} ` +
    `lum=${color.lum} score=${color.score}`;
}

module.exports = {
  ROLES, ROLE_BONUS, channelValues, luminance, harmonyScore, createColor, renderColor,
};
