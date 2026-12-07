// Predicate filtering, stable sorts and top-K ranking.
function filterUnits(units, fields) {
  return units.filter((unit) => {
    if (fields.role !== undefined && unit.role !== fields.role) return false;
    if (fields.status !== undefined && unit.status !== fields.status) return false;
    if (fields.min_score !== undefined && unit.score < fields.min_score) return false;
    return true;
  }).sort((left, right) => (left.ident < right.ident ? -1 : left.ident > right.ident ? 1 : 0));
}

function renderUnit(unit) {
  return `UNIT id=${unit.ident} role=${unit.role} status=${unit.status} hp=${unit.hp} fuel=${unit.fuel} ammo=${unit.ammo} score=${unit.score} sorties=${unit.sorties}`;
}

function filterLines(units, fields) {
  const rows = filterUnits(units, fields);
  const lines = [`RESULT count=${rows.length}`];
  for (const unit of rows) lines.push(renderUnit(unit));
  return lines;
}

function rankUnits(units, limit) {
  return units.slice().sort((left, right) => {
    if (left.score !== right.score) return right.score - left.score;
    return left.ident < right.ident ? -1 : left.ident > right.ident ? 1 : 0;
  }).slice(0, limit);
}

function leaderboardLines(units, limit) {
  const ranked = rankUnits(units, limit);
  const lines = [`LEADERBOARD count=${ranked.length}`];
  let rank = 1;
  for (const unit of ranked) {
    lines.push(`RANK rank=${rank} id=${unit.ident} score=${unit.score}`);
    rank += 1;
  }
  return lines;
}

module.exports = { filterUnits, filterLines, rankUnits, leaderboardLines, renderUnit };
