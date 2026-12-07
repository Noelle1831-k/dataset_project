"use strict";

const { parseInteger, parsePower, validId } = require("./parser");
const { Alien, activeCount } = require("./store");

function initialize(game, tokens) {
    if (tokens.length !== 4) {
        return "ERR ARG";
    }
    const energy = parseInteger(tokens[1], 0, 10000);
    const ammo = parseInteger(tokens[2], 0, 10000);
    const capacity = parseInteger(tokens[3], 1, 50);
    if (energy === null || ammo === null || capacity === null) {
        return "ERR ARG";
    }
    game.reset(energy, ammo, capacity);
    return `OK INIT base=100 energy=${energy} ammo=${ammo} capacity=${capacity}`;
}

function deploy(game, tokens) {
    if (tokens.length !== 6) {
        return "ERR ARG";
    }
    const ident = tokens[1];
    if (!validId(ident)) {
        return "ERR ID";
    }
    const lane = parseInteger(tokens[2], 0, 7);
    const distance = parseInteger(tokens[3], 1, 100);
    const hp = parseInteger(tokens[4], 1, 500);
    const threat = parseInteger(tokens[5], 1, 100);
    if (lane === null || distance === null || hp === null || threat === null) {
        return "ERR ARG";
    }
    if (game.over) {
        return "ERR OVER";
    }
    if (activeCount(game) >= game.capacity) {
        return "ERR CAP";
    }
    if (game.find(ident) !== null) {
        return "ERR DUP";
    }
    let speed = 1 + Math.floor(threat / 20);
    if (speed > 5) {
        speed = 5;
    }
    game.add(new Alien(ident, lane, distance, hp, threat, speed));
    return `OK DEPLOY ${ident} ${activeCount(game)}`;
}

function fire(game, tokens) {
    if (tokens.length !== 3) {
        return "ERR ARG";
    }
    const ident = tokens[1];
    if (!validId(ident)) {
        return "ERR ID";
    }
    const power = parsePower(tokens[2]);
    if (power === null) {
        return "ERR ARG";
    }
    if (game.over) {
        return "ERR OVER";
    }
    const alien = game.find(ident);
    if (alien === null) {
        return "ERR NOID";
    }
    if (game.ammo <= 0) {
        return "ERR AMMO";
    }
    if (game.energy < power) {
        return "ERR ENERGY";
    }
    game.ammo -= 1;
    game.energy -= power;
    if (power >= alien.hp) {
        const gain = alien.threat * 10 + (100 - alien.distance);
        game.score += gain;
        game.kills += 1;
        game.remove(ident);
        return `OK FIRE ${ident} KILL ${gain}`;
    }
    alien.hp -= power;
    return `OK FIRE ${ident} HIT ${alien.hp}`;
}

function advance(game, tokens) {
    if (tokens.length !== 2) {
        return "ERR ARG";
    }
    const ticks = parseInteger(tokens[1], 1, 10);
    if (ticks === null) {
        return "ERR ARG";
    }
    if (game.over) {
        return "ERR OVER";
    }
    let breachesNow = 0;
    let tick = 0;
    while (tick < ticks) {
        tick += 1;
        let index = 0;
        while (index < game.aliens.length) {
            const alien = game.aliens[index];
            alien.distance -= alien.speed;
            if (alien.distance <= 0) {
                game.base -= alien.threat;
                if (game.base < 0) {
                    game.base = 0;
                }
                game.breaches += 1;
                breachesNow += 1;
                game.aliens.splice(index, 1);
            } else {
                index += 1;
            }
        }
        if (game.base === 0) {
            game.over = true;
            break;
        }
    }
    return `OK ADVANCE breaches=${breachesNow} active=${activeCount(game)} base=${game.base}`;
}

module.exports = { initialize, deploy, fire, advance };
