"use strict";

const ranking = require("./ranking");

function median(values) {
    if (values.length === 0) {
        return 0;
    }
    const ordered = values.slice().sort((left, right) => left - right);
    const middle = Math.floor(ordered.length / 2);
    if (ordered.length % 2 === 1) {
        return ordered[middle];
    }
    return Math.floor((ordered[middle - 1] + ordered[middle]) / 2);
}

function globalStats(game) {
    let troops = 0;
    let income = 0;
    let gold = 0;
    for (const region of game.regions) {
        troops += region.troops;
        income += region.income;
    }
    for (const faction of game.factions) {
        gold += faction.gold;
    }
    let strongest = game.regions[0];
    for (const region of game.regions) {
        if (region.troops > strongest.troops ||
            (region.troops === strongest.troops && region.id < strongest.id)) {
            strongest = region;
        }
    }
    const ownerCounts = game.factions.map((faction) => faction.name + ":" + faction.territories);
    return "STATS turn=" + game.turn + " regions=" + game.regions.length +
        " owned=" + ownerCounts.join(",") + " troops_total=" + troops +
        " income_total=" + income + " gold_total=" + gold +
        " median_troops=" + median(game.regions.map((region) => region.troops)) +
        " strongest=" + strongest.name;
}

function evaluationLine(game, owner) {
    return ranking.scoreLine(game, owner);
}

function reportLines(game, owner) {
    return [evaluationLine(game, owner)];
}

module.exports = { median, globalStats, evaluationLine, reportLines };
