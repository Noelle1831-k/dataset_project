"use strict";

const parser = require("./parser");
const store = require("./store");

function territoryLine(region) {
    return "T id=" + region.id + " name=" + region.name + " owner=" + region.owner +
        " terrain=" + region.terrain + " troops=" + region.troops + " defense=" + region.defense +
        " income=" + region.income + " neighbors=" + parser.csvIds(region.neighbors);
}

function factionLine(faction) {
    return "F name=" + faction.name + " gold=" + faction.gold + " territories=" + faction.territories +
        " troops=" + faction.troops + " income=" + faction.income;
}

function reportState(game, owner) {
    const lines = ["STATE turn=" + game.turn + " scenario=" + game.scenario + " max_turns=" + game.maxTurns];
    for (const faction of game.factions) {
        if (owner === null || faction.name === owner) {
            lines.push(factionLine(faction));
        }
    }
    for (const region of game.regions) {
        if (owner === null || region.owner === owner) {
            lines.push(territoryLine(region));
        }
    }
    return lines;
}

function reportTerritory(game, regionId) {
    const region = store.findRegion(game, regionId);
    if (region === null) {
        return null;
    }
    return ["TERRITORY id=" + regionId, territoryLine(region)];
}

function reportOwner(game, owner) {
    const faction = store.getFaction(game, owner);
    if (faction === null) {
        return null;
    }
    const lines = ["OWNER name=" + owner, factionLine(faction)];
    for (const region of game.regions) {
        if (region.owner === owner) {
            lines.push(territoryLine(region));
        }
    }
    return lines;
}

function reportAdjacent(game, regionId) {
    const region = store.findRegion(game, regionId);
    if (region === null) {
        return null;
    }
    return ["ADJ id=" + regionId + " neighbors=" + parser.csvIds(region.neighbors)];
}

function shortestPath(game, startId, endId) {
    const previous = new Map();
    previous.set(startId, null);
    const queue = [startId];
    let head = 0;
    while (head < queue.length) {
        const current = queue[head];
        head += 1;
        if (current === endId) {
            break;
        }
        for (const neighbor of store.neighborIds(game, current)) {
            if (!previous.has(neighbor)) {
                previous.set(neighbor, current);
                queue.push(neighbor);
            }
        }
    }
    if (!previous.has(endId)) {
        return [];
    }
    const route = [];
    let cursor = endId;
    while (cursor !== null) {
        route.push(cursor);
        cursor = previous.get(cursor);
    }
    route.reverse();
    return route;
}

function reportPath(game, startId, endId) {
    if (store.findRegion(game, startId) === null || store.findRegion(game, endId) === null) {
        return null;
    }
    const route = shortestPath(game, startId, endId);
    return "PATH from=" + startId + " to=" + endId + " hops=" + (route.length - 1) +
        " route=" + parser.csvIds(route);
}

module.exports = { territoryLine, factionLine, reportState, reportTerritory, reportOwner, reportAdjacent,
                   shortestPath, reportPath };
