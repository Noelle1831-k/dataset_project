const history = require("./history");
const { parseId, parseInteger } = require("./parser");
const { MAX_CARS, addCar, findCar, findIndex, removeCar, resetState } = require("./store");

function cmdInit(state, args) {
  if (args.length !== 3) {
    return "ERR BAD_ARGS";
  }
  const trackLen = parseInteger(args[0], 10, 100000);
  const timeLimit = parseInteger(args[1], 1, 100000);
  const fuelCap = parseInteger(args[2], 1, 100000);
  if (trackLen === null || timeLimit === null || fuelCap === null) {
    return "ERR BAD_ARGS";
  }
  resetState(state, trackLen, timeLimit, fuelCap);
  return `OK INIT ${trackLen} ${timeLimit} ${fuelCap}`;
}

function cmdAdd(state, args) {
  if (args.length !== 3) {
    return "ERR BAD_ARGS";
  }
  const cid = args[0];
  if (!parseId(cid)) {
    return "ERR BAD_ID";
  }
  const speed = parseInteger(args[1], 10, 500);
  const eff = parseInteger(args[2], 1, 100);
  if (speed === null || eff === null) {
    return "ERR BAD_ARGS";
  }
  if (findIndex(state, cid) >= 0) {
    return "ERR DUP_ID";
  }
  if (state.cars.length >= MAX_CARS) {
    return "ERR CAPACITY";
  }
  if (!history.record(state, "ADD")) {
    return "ERR HISTORY_FULL";
  }
  addCar(state, cid, speed, eff);
  return `OK ADD ${cid}`;
}

function cmdTune(state, args) {
  if (args.length !== 3) {
    return "ERR BAD_ARGS";
  }
  const cid = args[0];
  if (!parseId(cid)) {
    return "ERR BAD_ID";
  }
  const car = findCar(state, cid);
  if (car === null) {
    return "ERR NO_CAR";
  }
  const speed = parseInteger(args[1], 10, 500);
  const eff = parseInteger(args[2], 1, 100);
  if (speed === null || eff === null) {
    return "ERR BAD_ARGS";
  }
  if (!history.record(state, "TUNE")) {
    return "ERR HISTORY_FULL";
  }
  car.speed = speed;
  car.eff = eff;
  return `OK TUNE ${cid} ${speed} ${eff}`;
}

function cmdRetire(state, args) {
  if (args.length !== 1) {
    return "ERR BAD_ARGS";
  }
  const cid = args[0];
  if (!parseId(cid)) {
    return "ERR BAD_ID";
  }
  const index = findIndex(state, cid);
  if (index < 0) {
    return "ERR NO_CAR";
  }
  if (!history.record(state, "RETIRE")) {
    return "ERR HISTORY_FULL";
  }
  removeCar(state, index);
  state.retired += 1;
  return `OK RETIRE ${cid}`;
}

function cmdDrive(state, args) {
  if (args.length !== 2) {
    return "ERR BAD_ARGS";
  }
  const cid = args[0];
  if (!parseId(cid)) {
    return "ERR BAD_ID";
  }
  const gear = parseInteger(args[1], 1, 5);
  if (gear === null) {
    return "ERR BAD_GEAR";
  }
  const car = findCar(state, cid);
  if (car === null) {
    return "ERR NO_CAR";
  }
  if (car.finished) {
    return "ERR FINISHED";
  }
  const distance = Math.floor((car.speed * gear + 9) / 10);
  const fuelUsed = Math.max(1, Math.floor((distance + car.eff - 1) / car.eff));
  if (car.fuel < fuelUsed) {
    return "ERR NO_FUEL";
  }
  if (car.elapsed + gear > state.timeLimit) {
    return "ERR NO_TIME";
  }
  if (!history.record(state, "DRIVE")) {
    return "ERR HISTORY_FULL";
  }
  const oldPos = car.pos;
  car.pos = Math.min(state.trackLen, oldPos + distance);
  car.elapsed += gear;
  car.fuel -= fuelUsed;
  car.points += distance;
  for (let position = oldPos + 1; position <= car.pos; position += 1) {
    if (position % 6 === 0) {
      car.points += 20;
    }
    if (position % 11 === 0) {
      car.points -= 15;
      if (car.points < 0) {
        car.points = 0;
      }
    }
  }
  if (car.pos >= state.trackLen) {
    car.finished = 1;
  }
  const status = car.finished ? "FIN" : "RUN";
  return `OK DRIVE ${cid} ${car.pos} ${car.elapsed} ${car.fuel} ${car.points} ${status}`;
}

module.exports = { cmdInit, cmdAdd, cmdTune, cmdRetire, cmdDrive };
