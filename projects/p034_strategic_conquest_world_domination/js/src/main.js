"use strict";

const fs = require("fs");
const parser = require("./parser");
const store = require("./store");
const mutations = require("./mutations");
const history = require("./history");
const query = require("./query");
const ranking = require("./ranking");
const analytics = require("./analytics");

function emitMutation(game, hist, command, tokens) {
    history.historyPush(hist, game);
    if (command === "MARCH") {
        if (!parser.argCount(tokens, 4)) {
            history.historyDiscard(hist);
            return ["ERR ARG_COUNT"];
        }
        const source = parser.parseInteger(tokens[1]);
        const target = parser.parseInteger(tokens[2]);
        const sent = parser.parseInteger(tokens[3]);
        if (source === null || target === null || sent === null) {
            history.historyDiscard(hist);
            return ["ERR ARG_TYPE"];
        }
        const result = mutations.doMarch(game, source, target, sent);
        if (result.error !== null) {
            history.historyDiscard(hist);
            return [result.error];
        }
        return [mutations.marchText("OK MARCH", result.payload)];
    }
    if (command === "RECRUIT") {
        if (!parser.argCount(tokens, 3)) {
            history.historyDiscard(hist);
            return ["ERR ARG_COUNT"];
        }
        const territoryId = parser.parseInteger(tokens[1]);
        const amount = parser.parseInteger(tokens[2]);
        if (territoryId === null || amount === null) {
            history.historyDiscard(hist);
            return ["ERR ARG_TYPE"];
        }
        const result = mutations.doRecruit(game, territoryId, amount);
        if (result.error !== null) {
            history.historyDiscard(hist);
            return [result.error];
        }
        return ["OK RECRUIT territory=" + result.payload.id + " troops=" + result.payload.troops +
                " gold=" + result.payload.gold];
    }
    if (command === "FORTIFY") {
        if (!parser.argCount(tokens, 3)) {
            history.historyDiscard(hist);
            return ["ERR ARG_COUNT"];
        }
        const territoryId = parser.parseInteger(tokens[1]);
        const points = parser.parseInteger(tokens[2]);
        if (territoryId === null || points === null) {
            history.historyDiscard(hist);
            return ["ERR ARG_TYPE"];
        }
        const result = mutations.doFortify(game, territoryId, points);
        if (result.error !== null) {
            history.historyDiscard(hist);
            return [result.error];
        }
        return ["OK FORTIFY territory=" + result.payload.id + " defense=" + result.payload.defense +
                " gold=" + result.payload.gold];
    }
    history.historyDiscard(hist);
    return ["ERR UNKNOWN_COMMAND"];
}

function reportCommand(game, tokens) {
    if (tokens.length < 2) {
        return ["ERR ARG_COUNT"];
    }
    const kind = tokens[1];
    if (kind === "STATE") {
        if (tokens.length > 3) {
            return ["ERR ARG_COUNT"];
        }
        const owner = tokens.length === 3 ? tokens[2] : null;
        if (owner !== null && !parser.ownerExists(owner)) {
            return ["ERR UNKNOWN_OWNER"];
        }
        return query.reportState(game, owner);
    }
    if (kind === "EVAL") {
        if (tokens.length > 3) {
            return ["ERR ARG_COUNT"];
        }
        const owner = tokens.length === 3 ? tokens[2] : "P1";
        if (!parser.ownerExists(owner)) {
            return ["ERR UNKNOWN_OWNER"];
        }
        return [analytics.evaluationLine(game, owner)];
    }
    if (kind === "STATS") {
        return parser.argCount(tokens, 2) ? [analytics.globalStats(game)] : ["ERR ARG_COUNT"];
    }
    if (kind === "TERRITORY" || kind === "ADJACENT") {
        if (!parser.argCount(tokens, 3)) {
            return ["ERR ARG_COUNT"];
        }
        const regionId = parser.parseInteger(tokens[2]);
        if (regionId === null) {
            return ["ERR ARG_TYPE"];
        }
        const lines = kind === "TERRITORY" ? query.reportTerritory(game, regionId) : query.reportAdjacent(game, regionId);
        return lines === null ? ["ERR UNKNOWN_TERRITORY"] : lines;
    }
    if (kind === "OWNER") {
        if (!parser.argCount(tokens, 3)) {
            return ["ERR ARG_COUNT"];
        }
        if (!parser.ownerExists(tokens[2])) {
            return ["ERR UNKNOWN_OWNER"];
        }
        const lines = query.reportOwner(game, tokens[2]);
        return lines === null ? ["ERR UNKNOWN_OWNER"] : lines;
    }
    if (kind === "PATH") {
        if (!parser.argCount(tokens, 4)) {
            return ["ERR ARG_COUNT"];
        }
        const start = parser.parseInteger(tokens[2]);
        const end = parser.parseInteger(tokens[3]);
        if (start === null || end === null) {
            return ["ERR ARG_TYPE"];
        }
        const line = query.reportPath(game, start, end);
        return line === null ? ["ERR UNKNOWN_TERRITORY"] : [line];
    }
    if (kind === "RANK") {
        if (tokens.length > 3) {
            return ["ERR ARG_COUNT"];
        }
        const limit = tokens.length === 2 ? 3 : parser.validLimit(tokens[2], 1, 3);
        if (limit === null) {
            return ["ERR RANGE"];
        }
        return ranking.rankingLines(game, limit);
    }
    return ["ERR UNKNOWN_REPORT"];
}

function dispatch(tokens, game, hist) {
    if (tokens.length === 0) {
        return [[], game, false];
    }
    const command = tokens[0];
    if (command === "QUIT") {
        if (!parser.argCount(tokens, 1)) {
            return [["ERR ARG_COUNT"], game, false];
        }
        return [["OK QUIT"], game, true];
    }
    if (command === "INIT") {
        if (!parser.argCount(tokens, 2)) {
            return [["ERR ARG_COUNT"], game, false];
        }
        const scenario = parser.parseInteger(tokens[1]);
        if (scenario === null) {
            return [["ERR ARG_TYPE"], game, false];
        }
        if (scenario < 1 || scenario > 3) {
            return [["ERR RANGE"], game, false];
        }
        const fresh = store.newGame(scenario);
        history.historyClear(hist);
        return [["OK INIT scenario=" + scenario + " turn=1 max_turns=20 territories=7"], fresh, false];
    }
    if (game === null) {
        return [["ERR NO_INIT"], game, false];
    }
    if (command === "MARCH" || command === "RECRUIT" || command === "FORTIFY") {
        return [emitMutation(game, hist, command, tokens), game, false];
    }
    if (command === "STEP") {
        if (!parser.argCount(tokens, 1)) {
            return [["ERR ARG_COUNT"], game, false];
        }
        history.historyPush(hist, game);
        const result = mutations.doStep(game);
        if (result.error !== null) {
            history.historyDiscard(hist);
            return [[result.error], game, false];
        }
        const lines = ["OK STEP turn=" + game.turn + " income=" + result.gained + " ai_actions=" + result.actions];
        return [lines.concat(result.lines), game, false];
    }
    if (command === "UNDO") {
        if (!parser.argCount(tokens, 1)) {
            return [["ERR ARG_COUNT"], game, false];
        }
        const restored = history.historyUndo(hist);
        if (restored === null) {
            return [["ERR HISTORY_EMPTY"], game, false];
        }
        const line = "OK UNDO turn=" + restored.turn + " gold=" + store.getFaction(restored, "P1").gold;
        return [[line], restored, false];
    }
    if (command === "REPORT") {
        return [reportCommand(game, tokens), game, false];
    }
    return [["ERR UNKNOWN_COMMAND"], game, false];
}

function run() {
    const input = fs.readFileSync(0, "utf8");
    let game = null;
    const hist = history.newHistory();
    const output = [];
    for (const raw of input.split("\n")) {
        const tokens = parser.tokenize(raw);
        if (tokens.length === 0) {
            continue;
        }
        const outcome = dispatch(tokens, game, hist);
        game = outcome[1];
        for (const line of outcome[0]) {
            output.push(line);
        }
        if (outcome[2]) {
            break;
        }
    }
    if (output.length > 0) {
        process.stdout.write(output.join("\n") + "\n");
    }
}

run();
