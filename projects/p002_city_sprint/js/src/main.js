"use strict";

const fs = require("fs");
const analytics = require("./analytics");
const historyModule = require("./history");
const mutations = require("./mutations");
const parser = require("./parser");
const query = require("./query");
const ranking = require("./ranking");
const store = require("./store");

function handle(tokens, state, history) {
    const command = tokens[0];
    if (command === "INIT") {
        parser.requireCount(tokens, 2);
        const capacity = parser.parseBounded(tokens[1], 1, store.MAX_CAPACITY);
        store.resetState(state, capacity);
        history.clear();
        console.log("OK init " + capacity);
        return true;
    }
    if (!state.initialized) {
        console.log("ERR STATE");
        return true;
    }
    if (command === "ADD") {
        parser.requireCount(tokens, 6);
        const rid = parser.parseRacerId(tokens[1]);
        const name = tokens[2];
        if (!parser.validName(name)) {
            throw new parser.ParseError("SYNTAX");
        }
        const speed = parser.parseBounded(tokens[3], 100, 400);
        const handling = parser.parseBounded(tokens[4], 0, 10);
        const stamina = parser.parseBounded(tokens[5], 0, 100);
        const code = store.canAdd(state, rid);
        if (code !== null) {
            console.log("ERR " + code);
            return true;
        }
        history.record(state, "ADD");
        mutations.addRacer(state, rid, name, speed, handling, stamina);
        console.log("OK add " + rid);
    } else if (command === "DEL") {
        parser.requireCount(tokens, 2);
        const rid = parser.parseRacerId(tokens[1]);
        if (store.findRacer(state, rid) === undefined) {
            console.log("ERR NOTFOUND");
            return true;
        }
        history.record(state, "DEL");
        mutations.deleteRacer(state, rid);
        console.log("OK del " + rid);
    } else if (command === "STEP") {
        parser.requireCount(tokens, 2);
        const ticks = parser.parseBounded(tokens[1], 1, 200);
        history.record(state, "STEP");
        mutations.stepRace(state, ticks);
        const top = ranking.leader(state);
        const leaderId = top === null ? "-" : top.rid;
        const finished = ranking.finishedCount(state);
        console.log("OK step " + ticks + " finished=" + finished + " leader=" + leaderId);
    } else if (command === "QUERY") {
        if (tokens.length < 2) {
            throw new parser.ParseError("SYNTAX");
        }
        if (tokens[1] === "ALL") {
            let minimum = 0;
            if (tokens.length === 3) {
                minimum = parser.parseBounded(tokens[2], 0, 1000000000);
            } else if (tokens.length !== 2) {
                throw new parser.ParseError("SYNTAX");
            }
            query.queryAll(state, minimum);
        } else {
            parser.requireCount(tokens, 2);
            const rid = parser.parseRacerId(tokens[1]);
            const racer = query.queryOne(state, rid);
            if (racer === null) {
                console.log("ERR NOTFOUND");
            } else {
                query.printRacer(racer);
            }
        }
    } else if (command === "RANK") {
        parser.requireCount(tokens, 2);
        const limit = parser.parseBounded(tokens[1], 1, store.MAX_CAPACITY);
        ranking.printRank(state, limit);
    } else if (command === "UNDO") {
        parser.requireCount(tokens, 1);
        if (history.isEmpty()) {
            console.log("ERR EMPTY");
        } else {
            const kind = history.undo(state);
            console.log("OK undo " + kind);
        }
    } else if (command === "STATS") {
        parser.requireCount(tokens, 1);
        analytics.printStats(state);
    } else if (command === "QUIT") {
        parser.requireCount(tokens, 1);
        return false;
    } else {
        console.log("ERR UNKNOWN");
    }
    return true;
}

function main() {
    const input = fs.readFileSync(0, "utf8");
    const state = store.newState();
    const history = new historyModule.History();
    const lines = input.split(/\r?\n/);
    for (const line of lines) {
        const tokens = parser.tokenize(line);
        if (tokens.length === 0) {
            continue;
        }
        try {
            if (!handle(tokens, state, history)) {
                break;
            }
        } catch (error) {
            if (error instanceof parser.ParseError) {
                console.log("ERR " + error.code);
            } else {
                throw error;
            }
        }
    }
}

main();
