"use strict";

function max3(a, b, c) {
  let best = a;
  if (b > best) {
    best = b;
  }
  if (c > best) {
    best = c;
  }
  return best;
}

function formPoints(store, tid) {
  const played = [];
  for (const fid of store.fixtureIdsSorted()) {
    const fixture = store.fixtures[fid];
    if (!fixture.evaluated) {
      continue;
    }
    if (fixture.home !== tid && fixture.away !== tid) {
      continue;
    }
    played.push(fixture);
  }
  let total = 0;
  let start = played.length - 5;
  if (start < 0) {
    start = 0;
  }
  let idx = start;
  while (idx < played.length) {
    const fixture = played[idx];
    if (fixture.actual === "DRAW") {
      total += 1;
    } else if (fixture.actual === "HOME" && fixture.home === tid) {
      total += 3;
    } else if (fixture.actual === "AWAY" && fixture.away === tid) {
      total += 3;
    }
    idx += 1;
  }
  return total;
}

function teamPower(store, tid, atHome) {
  const team = store.teams[tid];
  const games = team.w + team.d + team.l;
  const den = games > 0 ? games : 1;
  const attack = Math.floor(team.gf * 100 / den);
  const defence = Math.floor(team.ga * 100 / den);
  const form = formPoints(store, tid);
  let power = 30 * team.w + 10 * team.d - 15 * team.l;
  power = power + form * 25 + attack - defence;
  if (atHome) {
    power = power + 200;
  }
  return power;
}

function distribution(store, fid) {
  const fixture = store.fixtures[fid];
  let homeStrength = teamPower(store, fixture.home, true) + 1200;
  let awayStrength = teamPower(store, fixture.away, false) + 1200;
  if (homeStrength < 1) {
    homeStrength = 1;
  }
  if (awayStrength < 1) {
    awayStrength = 1;
  }
  const drawWeight = Math.floor((homeStrength + awayStrength) / 3) + 300;
  const total = homeStrength + awayStrength + drawWeight;
  const pHome = Math.floor(homeStrength * 10000 / total);
  const pAway = Math.floor(awayStrength * 10000 / total);
  const pDraw = 10000 - pHome - pAway;
  return [pHome, pDraw, pAway];
}

function pickOutcome(pHome, pDraw, pAway) {
  if (pHome >= pDraw && pHome >= pAway) {
    return "HOME";
  }
  if (pDraw >= pAway) {
    return "DRAW";
  }
  return "AWAY";
}

function skillScore(pHome, pDraw, pAway, actual) {
  const flagHome = actual === "HOME" ? 1 : 0;
  const flagDraw = actual === "DRAW" ? 1 : 0;
  const flagAway = actual === "AWAY" ? 1 : 0;
  const errHome = Math.abs(flagHome * 10000 - pHome);
  const errDraw = Math.abs(flagDraw * 10000 - pDraw);
  const errAway = Math.abs(flagAway * 10000 - pAway);
  const brier = Math.floor((errHome * errHome + errDraw * errDraw + errAway * errAway) / 10000);
  let skill = 10000 - Math.floor(brier / 2);
  if (skill < 0) {
    skill = 0;
  }
  return skill;
}

function statsReport(store) {
  let preds = 0;
  let evals = 0;
  let correct = 0;
  let sumSkill = 0;
  let sumConf = 0;
  for (const fid of Object.keys(store.fixtures)) {
    const fixture = store.fixtures[fid];
    if (fixture.hasPred) {
      preds += 1;
      sumConf += max3(fixture.ph, fixture.pd, fixture.pa);
    }
    if (fixture.evaluated) {
      evals += 1;
      sumSkill += fixture.skill;
      if (fixture.pick === fixture.actual) {
        correct += 1;
      }
    }
  }
  let acc = 0;
  if (evals > 0) {
    acc = Math.floor(correct * 10000 / evals);
  }
  let avgSkill = 0;
  if (evals > 0) {
    avgSkill = Math.floor(sumSkill / evals);
  }
  let avgConf = 0;
  if (preds > 0) {
    avgConf = Math.floor(sumConf / preds);
  }
  return "STATS teams=" + Object.keys(store.teams).length + " fixtures=" + store.fixtureCount() +
    " preds=" + preds + " evals=" + evals + " correct=" + correct + " acc_bp=" + acc +
    " avg_skill=" + avgSkill + " avg_conf=" + avgConf;
}

module.exports = { max3, formPoints, teamPower, distribution, pickOutcome, skillScore, statsReport };
