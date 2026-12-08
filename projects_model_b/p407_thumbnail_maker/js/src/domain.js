"use strict";

const DIM_MIN = 64;
const DIM_MAX = 4096;
const HASH_MOD = 1000000007;
const STYLES = ["CLEAN", "BOLD", "VIVID"];
const FILTERS = ["NONE", "WARM", "COOL", "MONO"];
const STYLE_BONUS = { CLEAN: 200, BOLD: 500, VIVID: 300 };
const FILTER_BONUS = { NONE: 0, WARM: 150, COOL: 200, MONO: 100 };

function buildEntity(ident, width, height, title, style = "CLEAN", filterName = "NONE") {
  return {
    ident,
    width,
    height,
    title,
    style,
    filterName,
    state: "DRAFT",
    revision: 1,
    renders: 0,
    score: 0,
    checksum: 0,
  };
}

function cloneEntity(entity) {
  return { ...entity };
}

function areaOf(entity) {
  return entity.width * entity.height;
}

function scoreFor(width, height, title, style, filterName) {
  const resolution = Math.min(6000, Math.floor((width * height) / 200));
  const aspect = Math.floor((width * 10000) / height);
  const deviation = Math.abs(aspect - 17778);
  const aspectPoints = Math.max(0, 3000 - Math.floor(deviation / 2));
  const titlePoints = Math.min(1200, title.length * 50);
  const total = resolution + aspectPoints + titlePoints
    + STYLE_BONUS[style] + FILTER_BONUS[filterName];
  return Math.min(10000, total);
}

function checksumFor(entity) {
  const text = [entity.ident, entity.width, entity.height, entity.title,
    entity.style, entity.filterName].join("|");
  let value = 17;
  for (let i = 0; i < text.length; i += 1) {
    value = (value * 131 + text.charCodeAt(i)) % HASH_MOD;
  }
  return (value * 131 + 23) % HASH_MOD;
}

function applyRender(entity) {
  const score = scoreFor(entity.width, entity.height, entity.title,
    entity.style, entity.filterName);
  entity.score = score;
  entity.checksum = checksumFor(entity);
  entity.state = "READY";
  entity.renders += 1;
  return entity;
}

module.exports = {
  DIM_MIN,
  DIM_MAX,
  STYLES,
  FILTERS,
  STYLE_BONUS,
  FILTER_BONUS,
  buildEntity,
  cloneEntity,
  areaOf,
  scoreFor,
  checksumFor,
  applyRender,
};
