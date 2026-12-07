"use strict";

const { scoreComponents } = require("./metrics");

function isRankable(party, registry) {
  return party.members.every((member) => registry.has(member));
}

function scanParties(parties, registry) {
  const rows = [];
  for (const party of Object.values(parties)) {
    if (!isRankable(party, registry)) {
      continue;
    }
    const heroes = party.members.map((member) => registry.require(member));
    const result = scoreComponents(heroes);
    rows.push({
      partyId: party.partyId,
      score: result.score,
      formedStep: party.formedStep,
      size: heroes.length,
    });
  }
  return rows;
}

function rankParties(parties, registry, limit) {
  const rows = scanParties(parties, registry);
  rows.sort((left, right) => {
    if (left.score !== right.score) {
      return right.score - left.score;
    }
    if (left.formedStep !== right.formedStep) {
      return left.formedStep - right.formedStep;
    }
    return left.partyId.localeCompare(right.partyId);
  });
  return rows.slice(0, limit).map((row, index) => ({
    rank: index + 1,
    partyId: row.partyId,
    score: row.score,
  }));
}

module.exports = { isRankable, scanParties, rankParties };
