"use strict";

const parser = require("./parser");

function carLine(car) {
  return (
    car.cid +
    " " +
    car.klass +
    " p=" +
    car.power +
    " g=" +
    car.grip +
    " w=" +
    car.weight +
    " lvl=" +
    car.level +
    " slots=" +
    car.slots
  );
}

function cmdList(garage, args) {
  if (args.length > 1) {
    return "ERR BAD_ARG";
  }
  let wanted = null;
  if (args.length === 1) {
    if (!parser.validClass(args[0])) {
      return "ERR BAD_CLASS";
    }
    wanted = args[0];
  }
  const lines = [];
  const cars = garage.sortedCars();
  for (let i = 0; i < cars.length; i += 1) {
    if (wanted !== null && cars[i].klass !== wanted) {
      continue;
    }
    lines.push(carLine(cars[i]));
  }
  lines.push("END LIST " + lines.length);
  return lines.join("\n");
}

function findByClass(garage, klass) {
  const picked = [];
  const cars = garage.sortedCars();
  for (let i = 0; i < cars.length; i += 1) {
    if (cars[i].klass === klass) {
      picked.push(cars[i]);
    }
  }
  return picked;
}

module.exports = { carLine, cmdList, findByClass };
