"use strict";

function rankSoldiers(world, k) {
  const ordered = world.soldiers.slice();
  ordered.sort((a, b) => {
    if (b.score !== a.score) {
      return b.score - a.score;
    }
    return a.id - b.id;
  });
  let limit = k;
  if (limit > ordered.length) {
    limit = ordered.length;
  }
  if (limit < 1) {
    return [];
  }
  return ordered.slice(0, limit);
}

function sortContacts(enemies) {
  const ordered = enemies.slice();
  ordered.sort((a, b) => {
    if (b.threat !== a.threat) {
      return b.threat - a.threat;
    }
    return a.id - b.id;
  });
  return ordered;
}

function rankReport(world, k) {
  const rows = rankSoldiers(world, k);
  const lines = ["RANK n=" + rows.length];
  let pos = 1;
  for (let i = 0; i < rows.length; i += 1) {
    const s = rows[i];
    lines.push("POS " + pos + " id=" + s.id + " score=" + s.score + " kills=" + s.kills);
    pos += 1;
  }
  return lines.join("\n");
}

module.exports = { rankSoldiers, sortContacts, rankReport };
