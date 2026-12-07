"use strict";

const { activeCount } = require("./store");

function meanDistance(aliens) {
    if (aliens.length === 0) {
        return 0;
    }
    let total = 0;
    for (const alien of aliens) {
        total += alien.distance;
    }
    return Math.floor(total / aliens.length);
}

function medianDistance(aliens) {
    if (aliens.length === 0) {
        return 0;
    }
    const values = aliens.map((alien) => alien.distance);
    values.sort((left, right) => left - right);
    const middle = Math.floor(values.length / 2);
    if (values.length % 2 === 1) {
        return values[middle];
    }
    return Math.floor((values[middle - 1] + values[middle]) / 2);
}

function buildStats(game) {
    const count = activeCount(game);
    const mean = meanDistance(game.aliens);
    const median = medianDistance(game.aliens);
    return "STATS " +
        `active=${count} kills=${game.kills} breaches=${game.breaches} ` +
        `base=${game.base} energy=${game.energy} ammo=${game.ammo} ` +
        `score=${game.score} mean=${mean} median=${median}`;
}

module.exports = { meanDistance, medianDistance, buildStats };
