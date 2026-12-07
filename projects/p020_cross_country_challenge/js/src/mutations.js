"use strict";

const { MAX_VEHICLES, Vehicle } = require("./store");
const { parseInteger, terrainBp, validId } = require("./parser");

function addVehicle(race, history, args) {
    if (args.length !== 4) {
        return "ERR ARG_COUNT";
    }
    const vid = args[0];
    if (!validId(vid)) {
        return "ERR ID";
    }
    const speed = parseInteger(args[1]);
    const fuel = parseInteger(args[2]);
    const grip = parseInteger(args[3]);
    if (speed === null || fuel === null || grip === null) {
        return "ERR TYPE";
    }
    if (speed < 10 || speed > 300 || fuel < 10 || fuel > 1000) {
        return "ERR RANGE";
    }
    if (grip < 1 || grip > 100) {
        return "ERR RANGE";
    }
    if (race.get(vid) !== undefined) {
        return "ERR DUPLICATE";
    }
    if (race.vehicles.size >= MAX_VEHICLES) {
        return "ERR CAPACITY";
    }
    if (!history.push(race)) {
        return "ERR HISTORY_FULL";
    }
    race.add(new Vehicle(vid, speed, fuel, grip));
    return "OK ADD " + vid;
}

function stepVehicle(race, history, args) {
    if (args.length !== 2) {
        return "ERR ARG_COUNT";
    }
    const vid = args[0];
    const throttle = parseInteger(args[1]);
    if (throttle === null) {
        return "ERR TYPE";
    }
    if (throttle < 0 || throttle > 100) {
        return "ERR RANGE";
    }
    const vehicle = race.get(vid);
    if (vehicle === undefined) {
        return "ERR UNKNOWN";
    }
    if (vehicle.finished) {
        return "ERR FINISHED";
    }
    if (!history.push(race)) {
        return "ERR HISTORY_FULL";
    }

    const bp = terrainBp(vehicle.progress);
    const base = vehicle.speed * throttle * bp * (50 + vehicle.grip);
    let distance = Math.floor(base / 100000000);
    distance = Math.floor(distance * (120 - vehicle.damage) / 120);
    const need = Math.floor(throttle / 10) + Math.floor(distance / 25) + 1;
    let shortage = 0;
    if (vehicle.fuel >= need) {
        vehicle.fuel -= need;
    } else if (vehicle.fuel > 0) {
        distance = Math.floor(distance / 2);
        vehicle.fuel = 0;
        shortage = 1;
    } else {
        distance = Math.floor(distance / 4);
        if (throttle > 0) {
            shortage = 1;
        }
    }

    const risk = Math.floor(throttle * (10000 - bp) / 10000);
    const gain = Math.floor(Math.floor(risk * (100 - vehicle.grip) / 100) / 6) + shortage;
    vehicle.damage = Math.min(100, vehicle.damage + gain);
    vehicle.progress = Math.min(race.track_len, vehicle.progress + distance);
    vehicle.ticks += 1;
    race.clock += 1;
    if (vehicle.progress >= race.track_len) {
        vehicle.progress = race.track_len;
        vehicle.finished = true;
        vehicle.finish_time = race.clock;
    }
    const finished = vehicle.finished ? 1 : 0;
    return "OK STEP " + vid + " " + distance + " " + vehicle.progress + " " +
        vehicle.fuel + " " + vehicle.damage + " " + finished;
}

module.exports = { addVehicle, stepVehicle };
