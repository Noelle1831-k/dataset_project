"use strict";
// Read-side queries: single car lookup and ordered fleet listing.

function formatCar(car) {
  return (
    "CAR " +
    car.id +
    " " +
    car.name +
    " " +
    car.grip +
    " " +
    car.power +
    " " +
    car.score +
    " " +
    car.combo +
    " " +
    car.state
  );
}

function findCar(world, cid) {
  for (let i = 0; i < world.cars.length; i += 1) {
    const car = world.cars[i];
    if (car.id === cid) {
      return car;
    }
  }
  return null;
}

function queryOne(world, cid) {
  const car = findCar(world, cid);
  if (car === null) {
    return null;
  }
  return [formatCar(car)];
}

function sortedById(world) {
  const cars = world.cars.slice();
  cars.sort((a, b) => a.id - b.id);
  return cars;
}

function queryAll(world) {
  const lines = [];
  const cars = sortedById(world);
  for (let i = 0; i < cars.length; i += 1) {
    lines.push(formatCar(cars[i]));
  }
  lines.push("END " + cars.length);
  return lines;
}

function listNames(world) {
  const names = [];
  const cars = sortedById(world);
  for (let i = 0; i < cars.length; i += 1) {
    names.push(cars[i].name);
  }
  return names;
}

module.exports = { formatCar, findCar, queryOne, sortedById, queryAll, listNames };
