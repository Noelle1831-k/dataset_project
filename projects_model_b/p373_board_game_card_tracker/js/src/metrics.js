"use strict";

const { CONDITIONS, cardScore } = require("./domain");

function reportLines(repository, tick) {
  const totals = repository.totals();
  const average = totals.cards > 0 ? Math.floor(totals.score / totals.cards) : 0;
  const lines = [
    `REPORT cards=${totals.cards} units=${totals.units} value=${totals.value} ` +
    `score=${totals.score} avg=${average} tick=${tick}`,
  ];
  const counts = repository.conditionCounts();
  const bucket = CONDITIONS.map((name) => `${name}=${counts[name] || 0}`).join(" ");
  lines.push(`CONDS ${bucket}`);
  const ranked = repository.allCards();
  ranked.sort((a, b) => (a.cardId < b.cardId ? -1 : a.cardId > b.cardId ? 1 : 0));
  ranked.sort((a, b) => cardScore(b) - cardScore(a));
  const top = ranked.slice(0, 3);
  lines.push(`LEADER count=${top.length}`);
  top.forEach((card, index) => {
    lines.push(`LEADER ${index + 1} id=${card.cardId} score=${cardScore(card)}`);
  });
  return lines;
}

module.exports = { reportLines };
