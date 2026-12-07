'use strict';

const {
  compareIdentifiers,
  tierForScore,
} = require('./domain');

function compareByScoreThenId(left, right) {
  if (left.score !== right.score) {
    return left.score > right.score ? -1 : 1;
  }
  return compareIdentifiers(left.ident, right.ident);
}

function compareLeaderboard(left, right) {
  if (left.score !== right.score) {
    return left.score > right.score ? -1 : 1;
  }
  if (left.missions !== right.missions) {
    return left.missions > right.missions ? -1 : 1;
  }
  return compareIdentifiers(left.ident, right.ident);
}

function filterRoster(registry, minimum, wantedStatus) {
  const rows = registry.all().filter((ninja) => {
    if (ninja.score < minimum) {
      return false;
    }
    return wantedStatus === 'ANY' || ninja.status === wantedStatus;
  });
  rows.sort(compareByScoreThenId);

  const lines = [`OK FILTER count=${rows.length}`];
  for (const ninja of rows) {
    lines.push(
      `NINJA id=${ninja.ident} name=${ninja.name} score=${ninja.score} hp=${ninja.hp} ` +
      `stamina=${ninja.stamina} stealth=${ninja.stealth} missions=${ninja.missions} ` +
      `status=${ninja.status}`,
    );
  }
  return { ok: true, lines };
}

function leaderboard(registry, limit) {
  const rows = registry.all().sort(compareLeaderboard).slice(0, limit);
  const lines = [`OK RANK count=${rows.length}`];
  rows.forEach((ninja, index) => {
    lines.push(
      `RANK rank=${index + 1} id=${ninja.ident} score=${ninja.score} ` +
      `missions=${ninja.missions} tier=${tierForScore(ninja.score)}`,
    );
  });
  return { ok: true, lines };
}

module.exports = {
  filterRoster,
  leaderboard,
  compareByScoreThenId,
  compareLeaderboard,
};
