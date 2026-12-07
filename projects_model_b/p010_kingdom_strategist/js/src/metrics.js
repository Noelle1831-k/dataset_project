"use strict";

const domain = require("./domain");
const search = require("./search");

function meanScore(rows) {
  if (rows.length === 0) {
    return 0;
  }
  let total = 0;
  for (const kingdom of rows) {
    total += domain.score(kingdom);
  }
  return Math.floor(total / rows.length);
}

function formatStatus(kingdom) {
  return (
    `KINGDOM id=${kingdom.kid} name=${kingdom.name} terrain=${kingdom.terrain} ` +
    `farm=${kingdom.farm} mine=${kingdom.mine} ` +
    `barracks=${kingdom.barracks} walls=${kingdom.walls} ` +
    `grain=${kingdom.grain} gold=${kingdom.gold} troops=${kingdom.troops} ` +
    `morale=${kingdom.morale} wins=${kingdom.wins} losses=${kingdom.losses} ` +
    `status=${kingdom.status} score=${domain.score(kingdom)}`
  );
}

function formatReport(registry, sort, limit) {
  const board = search.leaderboard(registry, sort, limit);
  const lines = [
    `REPORT count=${board.count} sort=${sort} limit=${limit} ` +
      `mean=${meanScore(board.rows)}`,
  ];
  board.rows.forEach((kingdom, index) => {
    lines.push(
      `RANK rank=${index + 1} id=${kingdom.kid} ` +
        `score=${domain.score(kingdom)} troops=${kingdom.troops}`
    );
  });
  return lines;
}

module.exports = {
  meanScore,
  formatStatus,
  formatReport,
};
