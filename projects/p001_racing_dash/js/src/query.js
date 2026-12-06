"use strict";

const { needArgs } = require("./parser");
const { rankRows } = require("./ranking");

function cmdState(world, args) {
  needArgs(args, 1);
  const race = world.require();
  const car = race.find(args[0]);
  const fields = [
    "STATE",
    car.id,
    car.status,
    String(car.pos),
    String(car.lane),
    String(car.ticks),
    String(car.traffic_hits),
    String(car.nos),
  ];
  return fields.join(" ");
}

function cmdStandings(world, args) {
  needArgs(args, 0);
  const race = world.require();
  const rows = rankRows(race.allCars());
  const lines = ["STANDINGS " + String(rows.length)];
  for (const row of rows) {
    const rank = row[0];
    const car = row[1];
    lines.push(
      "ROW " + String(rank) + " " + car.id + " " + car.status + " " +
      String(car.pos) + " " + String(car.ticks)
    );
  }
  return lines.join("\n");
}

function finishedCars(race) {
  return race.allCars().filter((car) => car.status === "FINISHED");
}

function crashedCars(race) {
  return race.allCars().filter((car) => car.status === "CRASHED");
}

module.exports = { cmdState, cmdStandings, finishedCars, crashedCars };
