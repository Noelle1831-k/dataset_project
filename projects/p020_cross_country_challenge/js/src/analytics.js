"use strict";

const { rankVehicles } = require("./ranking");

function collectStats(race) {
    const vehicles = race.allVehicles();
    const count = vehicles.length;
    let finished = 0;
    let totalProgress = 0;
    let totalDamage = 0;
    let totalFuel = 0;
    for (let index = 0; index < vehicles.length; index += 1) {
        const vehicle = vehicles[index];
        if (vehicle.finished) {
            finished += 1;
        }
        totalProgress += vehicle.progress;
        totalDamage += vehicle.damage;
        totalFuel += vehicle.fuel;
    }
    const ordered = rankVehicles(race);
    const leader = ordered.length > 0 ? ordered[0].vid : "-";
    return {
        count: count,
        finished: finished,
        leader: leader,
        avg_progress: count > 0 ? Math.floor(totalProgress / count) : 0,
        avg_damage: count > 0 ? Math.floor(totalDamage / count) : 0,
        avg_fuel: count > 0 ? Math.floor(totalFuel / count) : 0,
        clock: race.clock,
    };
}

function formatStats(race) {
    const stats = collectStats(race);
    return "STATS " + stats.count + " " + stats.finished + " " +
        stats.leader + " " + stats.avg_progress + " " +
        stats.avg_damage + " " + stats.avg_fuel + " " + stats.clock;
}

module.exports = { collectStats, formatStats };
