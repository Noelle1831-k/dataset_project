"use strict";

class Alien {
    constructor(ident, lane, distance, hp, threat, speed) {
        this.ident = ident;
        this.lane = lane;
        this.distance = distance;
        this.hp = hp;
        this.threat = threat;
        this.speed = speed;
    }
}

class Game {
    constructor() {
        this.initialized = false;
        this.base = 100;
        this.energy = 0;
        this.ammo = 0;
        this.capacity = 0;
        this.aliens = [];
        this.kills = 0;
        this.breaches = 0;
        this.score = 0;
        this.over = false;
    }

    reset(energy, ammo, capacity) {
        this.initialized = true;
        this.base = 100;
        this.energy = energy;
        this.ammo = ammo;
        this.capacity = capacity;
        this.aliens = [];
        this.kills = 0;
        this.breaches = 0;
        this.score = 0;
        this.over = false;
    }

    find(ident) {
        for (let index = 0; index < this.aliens.length; index += 1) {
            if (this.aliens[index].ident === ident) {
                return this.aliens[index];
            }
        }
        return null;
    }

    add(alien) {
        this.aliens.push(alien);
    }

    remove(ident) {
        for (let index = 0; index < this.aliens.length; index += 1) {
            if (this.aliens[index].ident === ident) {
                this.aliens.splice(index, 1);
                return true;
            }
        }
        return false;
    }
}

function copyAlien(alien) {
    return new Alien(alien.ident, alien.lane, alien.distance,
        alien.hp, alien.threat, alien.speed);
}

function cloneAliens(aliens) {
    return aliens.map((alien) => copyAlien(alien));
}

function activeCount(game) {
    return game.aliens.length;
}

function findLane(game, lane) {
    return game.aliens.filter((alien) => alien.lane === lane);
}

module.exports = {
    Alien,
    Game,
    copyAlien,
    cloneAliens,
    activeCount,
    findLane,
};
