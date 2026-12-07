"use strict";

const OWNERS = ["P1", "A1", "A2"];
const BASE_REGIONS = [
    { id: 1, name: "Aegean", terrain: "PLAIN", owner: "P1", troops: 28, defense: 8, income: 12, neighbors: [2, 3] },
    { id: 2, name: "Balkan", terrain: "FOREST", owner: "P1", troops: 21, defense: 10, income: 10, neighbors: [1, 3, 4] },
    { id: 3, name: "Anatolia", terrain: "MOUNTAIN", owner: "A1", troops: 35, defense: 16, income: 14, neighbors: [1, 2, 4, 5] },
    { id: 4, name: "Levant", terrain: "COAST", owner: "A1", troops: 24, defense: 9, income: 11, neighbors: [2, 3, 5, 6] },
    { id: 5, name: "Mesopotamia", terrain: "PLAIN", owner: "A2", troops: 31, defense: 7, income: 16, neighbors: [3, 4, 6, 7] },
    { id: 6, name: "Arabia", terrain: "FOREST", owner: "A2", troops: 18, defense: 12, income: 9, neighbors: [4, 5, 7] },
    { id: 7, name: "Nile", terrain: "COAST", owner: "P1", troops: 26, defense: 11, income: 13, neighbors: [5, 6] }
];

function terrainBonus(name) {
    if (name === "MOUNTAIN") {
        return 5;
    } else if (name === "FOREST") {
        return 3;
    } else if (name === "COAST") {
        return 2;
    } else if (name === "PLAIN") {
        return 1;
    }
    return 0;
}

function makeRegions() {
    return BASE_REGIONS.map((source) => {
        const region = Object.assign({}, source);
        region.neighbors = source.neighbors.slice();
        return region;
    });
}

function newGame(scenario) {
    const regions = makeRegions();
    const gold = { P1: 240, A1: 180, A2: 160 };
    if (scenario === 2) {
        gold.P1 = 265;
        for (const region of regions) {
            region.troops += region.owner === "P1" ? 5 : 4;
        }
    } else if (scenario === 3) {
        gold.P1 = 190;
        for (const region of regions) {
            region.income += 2;
            if (region.owner === "P1") {
                region.defense += 2;
            }
        }
    }
    const factions = OWNERS.map((name) => ({ name: name, gold: gold[name], territories: 0, troops: 0, income: 0 }));
    const game = { scenario: scenario, turn: 1, maxTurns: 20, regions: regions, factions: factions };
    recount(game);
    return game;
}

function cloneGame(game) {
    return JSON.parse(JSON.stringify(game));
}

function findRegion(game, regionId) {
    for (const region of game.regions) {
        if (region.id === regionId) {
            return region;
        }
    }
    return null;
}

function getFaction(game, name) {
    for (const faction of game.factions) {
        if (faction.name === name) {
            return faction;
        }
    }
    return null;
}

function neighborIds(game, regionId) {
    const region = findRegion(game, regionId);
    return region === null ? [] : region.neighbors.slice();
}

function recount(game) {
    for (const faction of game.factions) {
        faction.territories = 0;
        faction.troops = 0;
        faction.income = 0;
    }
    for (const region of game.regions) {
        const faction = getFaction(game, region.owner);
        if (faction !== null) {
            faction.territories += 1;
            faction.troops += region.troops;
            faction.income += region.income;
        }
    }
}

module.exports = { OWNERS, terrainBonus, newGame, cloneGame, findRegion, getFaction, neighborIds, recount };
