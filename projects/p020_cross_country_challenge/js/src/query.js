"use strict";

const { terrainCode } = require("./parser");

function findVehicle(race, vid) {
    if (race === null || !race.initialized) {
        return undefined;
    }
    return race.get(vid);
}

function formatState(vehicle) {
    const terrain = terrainCode(vehicle.progress);
    const finished = vehicle.finished ? 1 : 0;
    return "STATE " + vehicle.vid + " " + vehicle.progress + " " +
        vehicle.fuel + " " + vehicle.damage + " " + vehicle.ticks + " " +
        finished + " " + vehicle.finish_time + " " + terrain;
}

function queryVehicle(race, args) {
    if (args.length !== 1) {
        return "ERR ARG_COUNT";
    }
    const vehicle = findVehicle(race, args[0]);
    if (vehicle === undefined) {
        return "ERR UNKNOWN";
    }
    return formatState(vehicle);
}

function listVehicles(race) {
    if (!race.initialized) {
        return [];
    }
    return race.allVehicles();
}

module.exports = { findVehicle, formatState, queryVehicle, listVehicles };
