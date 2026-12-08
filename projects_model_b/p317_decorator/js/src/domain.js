"use strict";

const KINDS = ["PATTERN", "BORDER", "FRAME", "ORNAMENT"];
const MIN_INK = 0;
const MAX_INK = 999;
const MIN_SCALE = 1;
const MAX_SCALE = 400;
const MIN_SIDE = 1;
const MAX_SIDE = 999;
const MAX_MOTIFS = 1000;
const MAX_PANELS = 16;
const MAX_SLOTS = 128;
const JOURNAL_DEPTH = 32;

function effective(base, scale) {
  return Math.max(1, Math.floor((base * scale) / 100));
}

function fits(panelWidth, panelHeight, x, y, effWidth, effHeight) {
  return x >= 0 && y >= 0 && x + effWidth <= panelWidth &&
    y + effHeight <= panelHeight;
}

function createMotif(ident, kind, width, height, ink) {
  return Object.freeze({
    ident,
    kind,
    width,
    height,
    ink,
    area: width * height,
  });
}

function createPlacement(slot, motif, x, y, scale, ink) {
  return Object.freeze({
    slot,
    motif: motif.ident,
    x,
    y,
    scale,
    ink,
    width: motif.width,
    height: motif.height,
  });
}

function effWidth(placement) {
  return effective(placement.width, placement.scale);
}

function effHeight(placement) {
  return effective(placement.height, placement.scale);
}

function areaBps(placement) {
  return placement.width * placement.height * placement.scale * placement.scale;
}

function createPanel(name, width, height) {
  return { name, width, height, nextSlot: 1, placements: [] };
}

function snapshotPanel(panel) {
  return { nextSlot: panel.nextSlot, placements: panel.placements.slice() };
}

module.exports = {
  KINDS,
  MIN_INK,
  MAX_INK,
  MIN_SCALE,
  MAX_SCALE,
  MIN_SIDE,
  MAX_SIDE,
  MAX_MOTIFS,
  MAX_PANELS,
  MAX_SLOTS,
  JOURNAL_DEPTH,
  effective,
  fits,
  createMotif,
  createPlacement,
  effWidth,
  effHeight,
  areaBps,
  createPanel,
  snapshotPanel,
};
