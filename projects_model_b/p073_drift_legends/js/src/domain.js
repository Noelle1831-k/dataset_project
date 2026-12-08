"use strict";

const CAR_BONUS = { ae86: 8, s15: 6, rx7: 10 };
const CAR_NAMES = Object.keys(CAR_BONUS);

function computeScore(car, speed, angle, combo) {
  return speed * angle * combo + CAR_BONUS[car] * 10 + combo * 25;
}

function classify(score, combo) {
  if (combo >= 5 && score >= 15000) {
    return "LEGEND";
  }
  if (score >= 8000) {
    return "PRO";
  }
  return "ROOKIE";
}

function buildRun(driver, car, speed, angle, combo) {
  if (!Object.prototype.hasOwnProperty.call(CAR_BONUS, car)) {
    return null;
  }
  const score = computeScore(car, speed, angle, combo);
  return {
    driver,
    car,
    speed,
    angle,
    combo,
    score,
    grade: classify(score, combo),
  };
}

function cloneRun(run) {
  return {
    driver: run.driver,
    car: run.car,
    speed: run.speed,
    angle: run.angle,
    combo: run.combo,
    score: run.score,
    grade: run.grade,
  };
}

module.exports = { CAR_BONUS, CAR_NAMES, computeScore, classify, buildRun, cloneRun };
