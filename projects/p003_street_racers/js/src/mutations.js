"use strict";

const parser = require("./parser");
const { Car } = require("./store");

function handle_init(race, parts) {
  if (!parser.arity(parts, 4)) {
    return { lines: [], err: "ERR ARG" };
  }
  const track = parser.parse_int(parts[1], 1, 100000);
  const fuel = parser.parse_int(parts[2], 0, 100000);
  const limit = parser.parse_int(parts[3], 1, 100000);
  if (track === null || fuel === null || limit === null) {
    return { lines: [], err: "ERR ARG" };
  }
  race.reset(track, fuel, limit);
  const line = `OK INIT ${track} ${fuel} ${limit}`;
  return { lines: [line], err: null };
}

function handle_add(race, parts) {
  if (!race.initialized) {
    return { lines: [], err: "ERR STATE" };
  }
  if (!parser.arity(parts, 6)) {
    return { lines: [], err: "ERR ARG" };
  }
  const cid = parser.parse_int(parts[1], 1, 100000);
  const name = parser.parse_name(parts[2]);
  const speed = parser.parse_int(parts[3], 1, 100);
  const handling = parser.parse_int(parts[4], 1, 100);
  const nitro = parser.parse_int(parts[5], 0, 10);
  if (cid === null || name === null || speed === null || handling === null ||
    nitro === null) {
    return { lines: [], err: "ERR ARG" };
  }
  if (race.find(cid) !== null) {
    return { lines: [], err: "ERR DUPLICATE" };
  }
  if (race.full()) {
    return { lines: [], err: "ERR LIMIT" };
  }
  const car = new Car(cid, name, speed, handling, nitro, race.start_fuel);
  race.add_car(car);
  race.actions += 1;
  return { lines: [`OK ADD ${cid}`], err: null };
}

function handle_move(race, parts) {
  if (!race.initialized) {
    return { lines: [], err: "ERR STATE" };
  }
  if (!parser.arity(parts, 4)) {
    return { lines: [], err: "ERR ARG" };
  }
  const cid = parser.parse_int(parts[1], 1, 100000);
  const delta = parser.parse_int(parts[2], 1, 50);
  const boost = parser.parse_flag(parts[3]);
  if (cid === null || delta === null || boost === null) {
    return { lines: [], err: "ERR ARG" };
  }
  const car = race.find(cid);
  if (car === null) {
    return { lines: [], err: "ERR NOTFOUND" };
  }
  if (car.busted) {
    return { lines: [], err: "ERR BUSTED" };
  }
  if (car.finished) {
    return { lines: [], err: "ERR FINISHED" };
  }
  if (boost > car.nitro) {
    return { lines: [], err: "ERR NITRO" };
  }
  let step = delta;
  if (boost === 1) {
    step = Math.floor((delta * 3) / 2);
  }
  const cost = step;
  if (car.fuel < cost) {
    return { lines: [], err: "ERR FUEL" };
  }
  car.fuel -= cost;
  car.nitro -= boost;
  race.nitro_used += boost;
  car.pos += step;
  car.heat += Math.floor(delta / 2);
  if (boost === 1) {
    car.heat += 7;
  }
  race.tick += 1;
  race.actions += 1;
  const lines = [`OK MOVE ${cid} ${car.pos} ${car.heat} ${car.fuel}`];
  if (car.pos >= race.track_len) {
    car.pos = race.track_len;
    if (!car.finished) {
      car.finished = true;
      race.finish_counter += 1;
      car.order = race.finish_counter;
      lines.push(`FINISH ${cid} ${car.order}`);
    }
  }
  if (car.heat > race.heat_limit) {
    if (!car.busted) {
      car.busted = true;
      lines.push(`BUSTED ${cid}`);
    }
  }
  return { lines, err: null };
}

module.exports = { handle_init, handle_add, handle_move };
