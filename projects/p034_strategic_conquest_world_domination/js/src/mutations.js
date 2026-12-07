"use strict";

const store = require("./store");

function battle(game, source, target, sent) {
    const attack = sent * 100 + source.income * 2 + (game.turn % 3) * 4;
    const defend = target.troops * 100 + target.defense * 13 + store.terrainBonus(target.terrain) * 9 + (game.turn % 2) * 3;
    if (attack > defend) {
        let survivors = sent - Math.floor(target.troops / 2);
        if (survivors < 1) {
            survivors = 1;
        }
        const previousOwner = target.owner;
        target.owner = source.owner;
        target.troops = survivors;
        source.troops -= sent;
        return [true, previousOwner];
    }
    target.troops = Math.max(1, target.troops - Math.floor(sent / 4));
    source.troops -= sent;
    return [false, target.owner];
}

function marchText(prefix, payload) {
    return prefix + " from=" + payload.from + " to=" + payload.to + " result=" + payload.result +
        " owner=" + payload.owner + " troops=" + payload.troops + " attacker=" + payload.attacker +
        " turn=" + payload.turn;
}

function doMarch(game, sourceId, targetId, sent) {
    const source = store.findRegion(game, sourceId);
    if (source === null) {
        return { error: "ERR UNKNOWN_TERRITORY", payload: null };
    }
    const target = store.findRegion(game, targetId);
    if (target === null) {
        return { error: "ERR UNKNOWN_TERRITORY", payload: null };
    }
    if (source.owner !== "P1") {
        return { error: "ERR NOT_OWNER", payload: null };
    }
    if (sourceId === targetId) {
        return { error: "ERR SAME_TERRITORY", payload: null };
    }
    if (!source.neighbors.includes(targetId)) {
        return { error: "ERR NOT_ADJACENT", payload: null };
    }
    if (sent <= 0) {
        return { error: "ERR RANGE", payload: null };
    }
    if (sent >= source.troops) {
        return { error: "ERR NOT_ENOUGH_TROOPS", payload: null };
    }
    let result = "MOVE";
    let previousOwner = target.owner;
    if (target.owner === source.owner) {
        target.troops += sent;
        source.troops -= sent;
    } else {
        const outcome = battle(game, source, target, sent);
        result = outcome[0] ? "CAPTURE" : "REPELLED";
        previousOwner = outcome[1];
    }
    store.recount(game);
    const payload = { from: sourceId, to: targetId, result: result, owner: target.owner, troops: target.troops,
                      attacker: source.troops, turn: game.turn, previous: previousOwner };
    return { error: null, payload: payload };
}

function doRecruit(game, territoryId, amount) {
    const region = store.findRegion(game, territoryId);
    if (region === null) {
        return { error: "ERR UNKNOWN_TERRITORY", payload: null };
    }
    if (region.owner !== "P1") {
        return { error: "ERR NOT_OWNER", payload: null };
    }
    if (amount <= 0 || amount > 50) {
        return { error: "ERR RANGE", payload: null };
    }
    const faction = store.getFaction(game, "P1");
    const cost = amount * 3;
    if (faction.gold < cost) {
        return { error: "ERR NOT_ENOUGH_GOLD", payload: null };
    }
    faction.gold -= cost;
    region.troops += amount;
    store.recount(game);
    return { error: null, payload: { id: territoryId, troops: region.troops, gold: faction.gold } };
}

function doFortify(game, territoryId, points) {
    const region = store.findRegion(game, territoryId);
    if (region === null) {
        return { error: "ERR UNKNOWN_TERRITORY", payload: null };
    }
    if (region.owner !== "P1") {
        return { error: "ERR NOT_OWNER", payload: null };
    }
    if (points <= 0 || points > 10) {
        return { error: "ERR RANGE", payload: null };
    }
    if (region.defense >= 60) {
        return { error: "ERR DEFENSE_CAP", payload: null };
    }
    const faction = store.getFaction(game, "P1");
    const cost = points * 5;
    if (faction.gold < cost) {
        return { error: "ERR NOT_ENOUGH_GOLD", payload: null };
    }
    faction.gold -= cost;
    region.defense = Math.min(60, region.defense + points);
    return { error: null, payload: { id: territoryId, defense: region.defense, gold: faction.gold } };
}

function chooseAiMove(game, owner) {
    let best = null;
    for (const source of game.regions) {
        if (source.owner !== owner || source.troops < 6) {
            continue;
        }
        for (const targetId of source.neighbors) {
            const target = store.findRegion(game, targetId);
            if (target === null || target.owner === owner) {
                continue;
            }
            const priority = target.defense * 5 + target.troops * 2 - store.terrainBonus(target.terrain) * 3;
            const better = best === null || priority < best.priority ||
                (priority === best.priority && targetId < best.target.id) ||
                (priority === best.priority && targetId === best.target.id && source.id < best.source.id);
            if (better) {
                best = { priority: priority, source: source, target: target };
            }
        }
    }
    return best;
}

function aiPhase(game) {
    const lines = [];
    for (const owner of ["A1", "A2"]) {
        const choice = chooseAiMove(game, owner);
        if (choice === null) {
            continue;
        }
        let sent = Math.floor(choice.source.troops * 3 / 5);
        if (sent < 2) {
            sent = 2;
        }
        if (sent >= choice.source.troops) {
            sent = choice.source.troops - 1;
        }
        const outcome = battle(game, choice.source, choice.target, sent);
        store.recount(game);
        const payload = { from: choice.source.id, to: choice.target.id,
                          result: outcome[0] ? "CAPTURE" : "REPELLED", owner: choice.target.owner,
                          troops: choice.target.troops, attacker: choice.source.troops, turn: game.turn,
                          previous: outcome[1] };
        lines.push(marchText("AI MARCH", payload));
    }
    return lines;
}

function doStep(game) {
    if (game.turn >= game.maxTurns) {
        return { error: "ERR MAX_TURNS", gained: 0, actions: 0, lines: [] };
    }
    game.turn += 1;
    const gained = store.getFaction(game, "P1").income;
    for (const faction of game.factions) {
        faction.gold += faction.income;
    }
    store.recount(game);
    const lines = aiPhase(game);
    return { error: null, gained: gained, actions: lines.length, lines: lines };
}

module.exports = { battle, marchText, doMarch, doRecruit, doFortify, chooseAiMove, aiPhase, doStep };
