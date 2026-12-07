"use strict";

function accuracyBp(stats) {
  if (stats.passes === 0) {
    return 0;
  }
  return Math.floor(stats.completed * 10000 / stats.passes);
}

function cards(stats) {
  return `${stats.yellow},${stats.red}`;
}

function formatState(match) {
  const home = match.stats.home;
  const away = match.stats.away;
  return `STATE ${match.mid} home=${match.home} away=${match.away} ` +
    `venue=${match.venue} weather=${match.weather} t=${match.tick} ` +
    `score=${match.score.home}-${match.score.away} ` +
    `shots=${home.shots}-${away.shots} goals=${home.goals}-${away.goals} ` +
    `cards=${cards(home)}-${cards(away)}`;
}

function formatScore(match) {
  const home = match.stats.home;
  const away = match.stats.away;
  return `SCORE ${match.mid} score=${match.score.home}-${match.score.away} ` +
    `shots=${home.shots}-${away.shots} ontarget=${home.ontarget}-${away.ontarget} ` +
    `pass=${home.completed}/${home.passes}-${away.completed}/${away.passes} ` +
    `acc=${accuracyBp(home)}-${accuracyBp(away)} ` +
    `fouls=${home.fouls}-${away.fouls} cards=${cards(home)}-${cards(away)}`;
}

function meanGoals(matches) {
  if (matches.length === 0) {
    return 0;
  }
  let total = 0;
  for (let i = 0; i < matches.length; i += 1) {
    total += matches[i].score.home + matches[i].score.away;
  }
  return Math.floor(total / (2 * matches.length));
}

function medianShots(matches) {
  const values = matches.map(
    (match) => match.stats.home.shots + match.stats.away.shots,
  );
  if (values.length === 0) {
    return 0;
  }
  values.sort((left, right) => left - right);
  return values[Math.floor(values.length / 2)];
}

function percentile90(matches) {
  const values = matches.map(
    (match) => match.stats.home.shots + match.stats.away.shots,
  ).sort((left, right) => left - right);
  if (values.length === 0) {
    return 0;
  }
  const index = Math.floor((9 * values.length - 1) / 10);
  return values[Math.max(0, Math.min(index, values.length - 1))];
}

module.exports = {
  accuracyBp, cards, formatState, formatScore,
  meanGoals, medianShots, percentile90,
};
