"use strict";

const store = require("./store");

function ownerDefense(game, owner) {
    let total = 0;
    for (const region of game.regions) {
        if (region.owner === owner) {
            total += region.defense;
        }
    }
    return total;
}

function ownerTotals(game, owner) {
    const faction = store.getFaction(game, owner);
    if (faction === null) {
        return null;
    }
    const totals = { owner: owner, gold: faction.gold, territories: faction.territories,
                     troops: faction.troops, income: faction.income };
    totals.defense = ownerDefense(game, owner);
    totals.score = totals.territories * 120 + totals.troops * 3 + totals.income * 9 +
        totals.defense * 2 + Math.floor(totals.gold / 2);
    return totals;
}

function rankedOwners(game) {
    const rows = [];
    for (const name of ["P1", "A1", "A2"]) {
        const row = ownerTotals(game, name);
        if (row !== null) {
            rows.push(row);
        }
    }
    rows.sort((left, right) => {
        if (right.score !== left.score) {
            return right.score - left.score;
        }
        if (right.territories !== left.territories) {
            return right.territories - left.territories;
        }
        return left.owner < right.owner ? -1 : 1;
    });
    return rows;
}

function rankingLines(game, limit) {
    const rows = rankedOwners(game);
    const lines = ["RANK count=" + rows.length];
    let position = 1;
    for (const row of rows.slice(0, limit)) {
        lines.push("R pos=" + position + " owner=" + row.owner + " score=" + row.score +
            " territories=" + row.territories + " troops=" + row.troops);
        position += 1;
    }
    return lines;
}

function scoreLine(game, owner) {
    const row = ownerTotals(game, owner);
    if (row === null) {
        return null;
    }
    return "EVAL owner=" + owner + " score=" + row.score + " territories=" + row.territories +
        " troops=" + row.troops + " income=" + row.income + " gold=" + row.gold;
}

module.exports = { ownerDefense, ownerTotals, rankedOwners, rankingLines, scoreLine };
