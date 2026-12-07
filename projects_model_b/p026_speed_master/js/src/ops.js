"use strict";

// Stateful garage operations, range policy and personal-best triggers.
const { bounded, parseId, parseIntStrict, requireKeys, ProtocolError } = require("./lexer");
const {
  BOOST_RANGE,
  CORNERS_RANGE,
  GRIP_RANGE,
  LENGTH_RANGE,
  PAR_RANGE,
  POWER_RANGE,
  TIME_RANGE,
  buildCar,
  buildLap,
  buildTrack,
  classify,
  formScore,
  tierFor,
} = require("./domain");
const { formatForm } = require("./metrics");

function createOps(registry, journal) {
  function register(pairs) {
    // Create a vehicle, rejecting duplicate identifiers.
    const [carRaw, classRaw, powerRaw, gripRaw] = requireKeys(pairs, ["car", "class", "power", "grip"]);
    const ident = parseId(carRaw);
    const klass = classifyGuarded(classRaw);
    const power = bounded(parseIntStrict(powerRaw), POWER_RANGE[0], POWER_RANGE[1]);
    const grip = bounded(parseIntStrict(gripRaw), GRIP_RANGE[0], GRIP_RANGE[1]);
    if (registry.hasCar(ident)) {
      throw new ProtocolError("DUPLICATE");
    }
    journal.capture(registry.state());
    registry.addCar(buildCar(ident, klass, power, grip));
    return ["OK REGISTER car=" + ident + " class=" + klass];
  }

  function track(pairs) {
    // Create a circuit, rejecting duplicate identifiers.
    const [trackRaw, lengthRaw, cornersRaw, parRaw] = requireKeys(pairs, ["track", "length", "corners", "par"]);
    const ident = parseId(trackRaw);
    const length = bounded(parseIntStrict(lengthRaw), LENGTH_RANGE[0], LENGTH_RANGE[1]);
    const corners = bounded(parseIntStrict(cornersRaw), CORNERS_RANGE[0], CORNERS_RANGE[1]);
    const par = bounded(parseIntStrict(parRaw), PAR_RANGE[0], PAR_RANGE[1]);
    if (registry.hasTrack(ident)) {
      throw new ProtocolError("DUPLICATE");
    }
    journal.capture(registry.state());
    registry.addTrack(buildTrack(ident, length, corners, par));
    return ["OK TRACK track=" + ident + " par=" + par];
  }

  function lap(pairs) {
    // Record a lap and emit a PB line when the car improves.
    const [carRaw, trackRaw, timeRaw, boostRaw, cleanRaw] = requireKeys(pairs, ["car", "track", "time", "boost", "clean"]);
    const carId = parseId(carRaw);
    const trackId = parseId(trackRaw);
    if (!registry.hasCar(carId)) {
      throw new ProtocolError("NOT_FOUND");
    }
    if (!registry.hasTrack(trackId)) {
      throw new ProtocolError("NOT_FOUND");
    }
    const time = bounded(parseIntStrict(timeRaw), TIME_RANGE[0], TIME_RANGE[1]);
    const boost = bounded(parseIntStrict(boostRaw), BOOST_RANGE[0], BOOST_RANGE[1]);
    const clean = bounded(parseIntStrict(cleanRaw), 0, 1);
    const previous = [];
    const carLaps = registry.lapsOfCar(carId);
    for (let index = 0; index < carLaps.length; index += 1) {
      if (carLaps[index].track === trackId) {
        previous.push(carLaps[index].time);
      }
    }
    journal.capture(registry.state());
    registry.addLap(buildLap(carId, trackId, time, boost, clean));
    const lines = ["OK LAP car=" + carId + " track=" + trackId + " time=" + time];
    if (previous.length > 0) {
      let best = previous[0];
      for (let index = 1; index < previous.length; index += 1) {
        if (previous[index] < best) {
          best = previous[index];
        }
      }
      if (time < best) {
        lines.push("PB car=" + carId + " track=" + trackId + " best=" + time);
      }
    }
    return lines;
  }

  function form(pairs) {
    // Score a vehicle from its hardware and recorded attempts.
    const [carRaw] = requireKeys(pairs, ["car"]);
    const carId = parseId(carRaw);
    const car = registry.getCar(carId);
    if (car === undefined) {
      throw new ProtocolError("NOT_FOUND");
    }
    const laps = registry.lapsOfCar(carId);
    let cleanLaps = 0;
    let boostTotal = 0;
    for (let index = 0; index < laps.length; index += 1) {
      if (laps[index].clean === 1) {
        cleanLaps += 1;
      }
      boostTotal += laps[index].boost;
    }
    const score = formScore(car, cleanLaps, boostTotal);
    return [formatForm(carId, score, tierFor(score), laps.length)];
  }

  return { register, track, lap, form };
}

function classifyGuarded(raw) {
  // Translate the domain classification failure into a protocol error.
  try {
    return classify(raw);
  } catch (error) {
    throw new ProtocolError("BAD_ARG");
  }
}

module.exports = { createOps };
