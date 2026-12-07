"use strict";

const { parseInteger, validId } = require("./parser");
const { orderById, rankTop } = require("./ranking");

function alienLine(alien) {
    return `ALIEN ${alien.ident} ${alien.lane} ${alien.distance} ` +
        `${alien.hp} ${alien.threat} ${alien.speed}`;
}

function emit(aliens) {
    const lines = aliens.map((alien) => alienLine(alien));
    lines.push(`END ${aliens.length}`);
    return lines.join("\n");
}

function query(game, tokens) {
    if (tokens.length < 2) {
        return "ERR ARG";
    }
    const mode = tokens[1].toUpperCase();
    const active = game.aliens;
    if (mode === "ALL") {
        if (tokens.length !== 2) {
            return "ERR ARG";
        }
        return emit(orderById(active));
    }
    if (mode === "TOP") {
        if (tokens.length !== 3) {
            return "ERR ARG";
        }
        const limit = parseInteger(tokens[2], 1, 50);
        if (limit === null) {
            return "ERR ARG";
        }
        return emit(rankTop(active, limit));
    }
    if (mode === "LANE") {
        if (tokens.length !== 3) {
            return "ERR ARG";
        }
        const lane = parseInteger(tokens[2], 0, 7);
        if (lane === null) {
            return "ERR ARG";
        }
        const picked = active.filter((alien) => alien.lane === lane);
        return emit(orderById(picked));
    }
    if (mode === "RANGE") {
        if (tokens.length !== 4) {
            return "ERR ARG";
        }
        const low = parseInteger(tokens[2], 0, 100);
        const high = parseInteger(tokens[3], 0, 100);
        if (low === null || high === null || low > high) {
            return "ERR ARG";
        }
        const picked = [];
        for (const alien of active) {
            if (alien.distance >= low && alien.distance <= high) {
                picked.push(alien);
            }
        }
        return emit(orderById(picked));
    }
    if (mode === "ID") {
        if (tokens.length !== 3) {
            return "ERR ARG";
        }
        const ident = tokens[2];
        if (!validId(ident)) {
            return "ERR ID";
        }
        const found = game.find(ident);
        if (found === null) {
            return emit([]);
        }
        return emit([found]);
    }
    return "ERR ARG";
}

module.exports = { alienLine, emit, query };
