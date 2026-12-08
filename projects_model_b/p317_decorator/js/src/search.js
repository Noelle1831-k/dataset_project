"use strict";

const { areaBps } = require("./domain");

function compareMotifs(left, right) {
  if (left.area !== right.area) {
    return right.area - left.area;
  }
  if (left.ink !== right.ink) {
    return right.ink - left.ink;
  }
  if (left.ident < right.ident) {
    return -1;
  }
  return left.ident > right.ident ? 1 : 0;
}

function filterMotifs(motifs, kind, lowInk, highInk) {
  const selected = motifs.filter((motif) => (kind === "ANY" || motif.kind === kind)
    && lowInk <= motif.ink && motif.ink <= highInk);
  selected.sort(compareMotifs);
  return selected;
}

function comparePlacements(left, right) {
  const areaDelta = areaBps(right) - areaBps(left);
  if (areaDelta !== 0) {
    return areaDelta;
  }
  return left.slot - right.slot;
}

function topPlacements(placements, topK) {
  const ranked = placements.slice().sort(comparePlacements);
  return ranked.slice(0, Math.max(0, topK));
}

function indexBySlot(placements) {
  const table = new Map();
  for (const placement of placements) {
    table.set(placement.slot, placement);
  }
  return table;
}

function countKind(motifs, kind) {
  let total = 0;
  for (const motif of motifs) {
    if (kind === "ANY" || motif.kind === kind) {
      total += 1;
    }
  }
  return total;
}

module.exports = { filterMotifs, topPlacements, indexBySlot, countKind };
