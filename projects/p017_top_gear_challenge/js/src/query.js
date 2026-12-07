const { parseId } = require("./parser");
const { findCar } = require("./store");

function statusLabel(car) {
  if (car.finished) {
    return "FIN";
  }
  return "RUN";
}

function carStatusLine(car) {
  return `STATUS ${car.cid} ${car.speed} ${car.eff} ${car.pos} ` +
    `${car.fuel} ${car.elapsed} ${car.points} ${statusLabel(car)}`;
}

function cmdStatus(state, args) {
  if (args.length !== 1) {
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
  return carStatusLine(car);
}

module.exports = { statusLabel, carStatusLine, cmdStatus };
