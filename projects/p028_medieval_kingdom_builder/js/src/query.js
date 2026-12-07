"use strict";

const { kindOrder } = require("./store");

function filterKind(rows, kind) {
  if (kind === null || kind === undefined) {
    return rows.slice();
  }
  return rows.filter((row) => row.kind === kind);
}

function sortByName(rows) {
  return rows.slice().sort((a, b) => (a.name < b.name ? -1 : a.name > b.name ? 1 : 0));
}

function findTop(rows, scorer) {
  let best = null;
  let bestScore = -1;
  for (const row of rows) {
    const value = scorer(row);
    if (value > bestScore) {
      best = row;
      bestScore = value;
    } else if (value === bestScore && best !== null && row.name < best.name) {
      best = row;
    }
  }
  return best;
}

function stateLine(kingdom, score) {
  return (
    `STATE tick=${kingdom.tick} gold=${kingdom.gold} food=${kingdom.food} ` +
    `stone=${kingdom.stone} prestige=${kingdom.prestige} ` +
    `defense=${kingdom.defense} army=${kingdom.army} ` +
    `buildings=${kingdom.buildings.length} score=${score}`
  );
}

function listLines(kingdom, scorer, kind) {
  const rows = sortByName(filterKind(kingdom.buildings, kind));
  const lines = [];
  for (const row of rows) {
    lines.push(`LIST ${row.name} ${row.kind} L${row.level} score=${scorer(row)}`);
  }
  lines.push(`END count=${rows.length}`);
  return lines;
}

function typeReportLines(kingdom) {
  const lines = [];
  const rows = kingdom.buildings
    .slice()
    .sort((a, b) => kindOrder(a.kind) - kindOrder(b.kind));
  let index = 0;
  while (index < rows.length) {
    const kind = rows[index].kind;
    let count = 0;
    let levels = 0;
    let cursor = index;
    while (cursor < rows.length && rows[cursor].kind === kind) {
      count += 1;
      levels += rows[cursor].level;
      cursor += 1;
    }
    lines.push(`TYPE ${kind} count=${count} levels=${levels}`);
    index = cursor;
  }
  return lines;
}

module.exports = { filterKind, sortByName, findTop, stateLine, listLines, typeReportLines };
