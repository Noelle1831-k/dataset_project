"use strict";

const { SCALE } = require("./domain");

function statsLine(records) {
  const count = records.length;
  let totalUses = 0;
  let factorSum = 0;
  const uses = [];
  for (const record of records) {
    totalUses += record.uses;
    factorSum += record.factor;
    uses.push(record.uses);
  }
  const meanFactor = count === 0 ? 0 : Math.floor(factorSum / count);
  uses.sort((left, right) => left - right);
  const medianUses = count === 0 ? 0 : uses[(count - 1) >> 1];
  const maxUses = count === 0 ? 0 : uses[count - 1];
  return "STATS count=" + count + " total_uses=" + totalUses +
    " mean_factor=" + meanFactor + " median_uses=" + medianUses +
    " max_uses=" + maxUses;
}

function recordLine(record) {
  return "ITEM id=" + record.id + " category=" + record.category +
    " from=" + record.from + " to=" + record.to + " factor=" + record.factor +
    " offset=" + record.offset + " uses=" + record.uses;
}

function rankLines(records) {
  const lines = ["TOP count=" + records.length];
  records.forEach((record, index) => {
    lines.push("RANK rank=" + (index + 1) + " id=" + record.id +
      " category=" + record.category + " uses=" + record.uses);
  });
  return lines;
}

function scaleNote() {
  return "SCALE=" + SCALE;
}

module.exports = { statsLine, recordLine, rankLines, scaleNote };
