"use strict";

const parser = require("./parser");

function median(values) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice();
  ordered.sort(function (a, b) {
    return a - b;
  });
  const n = ordered.length;
  if (n % 2 === 1) {
    return ordered[(n - 1) / 2];
  }
  const low = ordered[n / 2 - 1];
  const high = ordered[n / 2];
  return Math.floor((low + high) / 2);
}

function statsCommand(engine, tokens) {
  if (tokens.length > 1) {
    throw new parser.CliError("EXTRA_ARGS");
  }
  const races = engine.races;
  const n = races.length;
  let totalTime = 0;
  let totalScore = 0;
  let totalWear = 0;
  let best = 0;
  const times = [];
  for (let i = 0; i < n; i += 1) {
    const race = races[i];
    totalTime += race.time;
    totalScore += race.score;
    totalWear += race.wear;
    times.push(race.time);
    if (race.score > best) {
      best = race.score;
    }
  }
  let meanTime = 0;
  let meanScore = 0;
  if (n > 0) {
    meanTime = Math.floor(totalTime / n);
    meanScore = Math.floor(totalScore / n);
  }
  return [
    "STATS races=" +
      n +
      " cars=" +
      engine.cars.length +
      " tracks=" +
      engine.tracks.length +
      " total_time=" +
      totalTime +
      " mean_time=" +
      meanTime +
      " median_time=" +
      median(times) +
      " best_score=" +
      best +
      " mean_score=" +
      meanScore +
      " wear=" +
      totalWear,
  ];
}

function stateCommand(engine, tokens) {
  if (tokens.length > 1) {
    throw new parser.CliError("EXTRA_ARGS");
  }
  const lines = [
    "STATE cars=" + engine.cars.length + " tracks=" + engine.tracks.length + " races=" + engine.races.length,
  ];
  for (let i = 0; i < engine.cars.length; i += 1) {
    const car = engine.cars[i];
    lines.push(
      "CAR " +
        car.id +
        " " +
        car.top +
        " " +
        car.accel +
        " " +
        car.handling +
        " races=" +
        car.races +
        " best=" +
        car.best +
        " wear=" +
        car.wear
    );
  }
  for (let i = 0; i < engine.tracks.length; i += 1) {
    const track = engine.tracks[i];
    lines.push(
      "TRACK " +
        track.id +
        " " +
        track.length +
        " " +
        track.corners +
        " runs=" +
        track.runs
    );
  }
  return lines;
}

module.exports = { median, statsCommand, stateCommand };
