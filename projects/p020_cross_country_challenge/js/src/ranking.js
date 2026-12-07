"use strict";

const { parseInteger } = require("./parser");

function compareRank(a, b) {
    if (a.progress !== b.progress) {
        return b.progress - a.progress;
    }
    if (a.finish_time !== b.finish_time) {
        return a.finish_time - b.finish_time;
    }
    if (a.damage !== b.damage) {
        return a.damage - b.damage;
    }
    if (a.vid < b.vid) {
        return -1;
    }
    if (a.vid > b.vid) {
        return 1;
    }
    return 0;
}

function rankVehicles(race, limit) {
    const ordered = race.allVehicles();
    ordered.sort(compareRank);
    if (limit === undefined || limit === null) {
        return ordered;
    }
    return ordered.slice(0, limit);
}

function formatRank(race, args) {
    if (args.length > 1) {
        return "ERR ARG_COUNT";
    }
    let limit = null;
    if (args.length === 1) {
        const parsed = parseInteger(args[0]);
        if (parsed === null) {
            return "ERR TYPE";
        }
        if (parsed < 1 || parsed > 64) {
            return "ERR RANGE";
        }
        limit = parsed;
    }
    const ordered = rankVehicles(race, limit);
    const total = race.vehicles.size;
    const lines = ["RANK " + ordered.length + " " + total];
    for (let index = 0; index < ordered.length; index += 1) {
        const vehicle = ordered[index];
        const finished = vehicle.finished ? 1 : 0;
        lines.push("RANK " + (index + 1) + " " + vehicle.vid + " " +
            vehicle.progress + " " + vehicle.fuel + " " + vehicle.damage +
            " " + finished + " " + vehicle.finish_time);
    }
    return lines.join("\n");
}

module.exports = { compareRank, rankVehicles, formatRank };
