"use strict";

const { terrainName } = require("./parser");
const { census } = require("./query");

function terrainHistogram(game) {
  const counts = [0, 0, 0, 0, 0];
  const troops = [0, 0, 0, 0, 0];
  for (const terr of game.territories) {
    let code = terr.terrain;
    if (code < 0 || code > 4) {
      code = 0;
    }
    counts[code] += 1;
    troops[code] += terr.troops;
  }
  return { counts, troops };
}

function medianOf(values) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice().sort((a, b) => a - b);
  return ordered[Math.floor((ordered.length - 1) / 2)];
}

function stats(game, args) {
  if (args.length !== 0) {
    return ["ERR SYNTAX"];
  }
  if (!game.ready) {
    return ["ERR INIT"];
  }
  const counts = census(game);
  const values = [];
  for (const terr of game.territories) {
    values.push(terr.troops);
  }
  let total = 0;
  let low = values[0];
  let high = values[0];
  for (const value of values) {
    total += value;
    if (value < low) {
      low = value;
    }
    if (value > high) {
      high = value;
    }
  }
  const average = Math.floor(total / values.length);
  const median = medianOf(values);
  let gold = 0;
  for (const emp of game.empires) {
    gold += emp.gold;
  }
  const hist = terrainHistogram(game);
  const lines = [`STATS terr=${game.count} owned=${counts.owned} neutral=${counts.neutral} water=${counts.water} troops=${total} avg=${average} median=${median} min=${low} max=${high} gold=${gold}`];
  for (let code = 0; code < 5; code += 1) {
    lines.push(`TERRAIN ${terrainName(code)} ${hist.counts[code]} ${hist.troops[code]}`);
  }
  return lines;
}

module.exports = { stats, medianOf, terrainHistogram };
