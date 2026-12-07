"use strict";

const fs = require("fs");
const { tokenize, parseId, parseValue, parseK } = require("./parser");
const { makeStore } = require("./store");
const { makeHistory } = require("./history");
const { addRecord, updateRecord, deleteRecord } = require("./mutations");
const { queryRange, queryReply } = require("./query");
const { predictionReply } = require("./ranking");
const { statsReply } = require("./analytics");

function parseValues(tokens) {
    const x1 = parseValue(tokens[0]);
    const x2 = parseValue(tokens[1]);
    const y = parseValue(tokens[2]);
    if (x1 === null || x2 === null || y === null) {
        return null;
    }
    return [x1, x2, y];
}

function handle(tokens, store, history) {
    const command = tokens[0];
    if (command === "ADD") {
        if (tokens.length !== 5) {
            return "ERR ARGS";
        }
        const recordId = parseId(tokens[1]);
        const values = parseValues(tokens.slice(2, 5));
        if (recordId === null || values === null) {
            return "ERR INT";
        }
        const error = addRecord(store, history, recordId, values[0], values[1], values[2]);
        return error === null ? "OK" : error;
    }
    if (command === "UPDATE") {
        if (tokens.length !== 5) {
            return "ERR ARGS";
        }
        const recordId = parseId(tokens[1]);
        const values = parseValues(tokens.slice(2, 5));
        if (recordId === null || values === null) {
            return "ERR INT";
        }
        const error = updateRecord(store, history, recordId, values[0], values[1], values[2]);
        return error === null ? "OK" : error;
    }
    if (command === "DEL") {
        if (tokens.length !== 2) {
            return "ERR ARGS";
        }
        const recordId = parseId(tokens[1]);
        if (recordId === null) {
            return "ERR INT";
        }
        const error = deleteRecord(store, history, recordId);
        return error === null ? "OK" : error;
    }
    if (command === "UNDO") {
        if (tokens.length !== 1) {
            return "ERR ARGS";
        }
        return history.undo(store);
    }
    if (command === "QUERY") {
        if (tokens.length !== 3) {
            return "ERR ARGS";
        }
        const low = parseValue(tokens[1]);
        const high = parseValue(tokens[2]);
        if (low === null || high === null) {
            return "ERR INT";
        }
        if (low > high) {
            return "ERR RANGE";
        }
        return queryReply(queryRange(store, low, high));
    }
    if (command === "PREDICT") {
        if (tokens.length !== 4) {
            return "ERR ARGS";
        }
        const k = parseK(tokens[1]);
        const x1 = parseValue(tokens[2]);
        const x2 = parseValue(tokens[3]);
        if (k === null || x1 === null || x2 === null) {
            return "ERR INT";
        }
        return predictionReply(store, k, x1, x2);
    }
    if (command === "STATS") {
        if (tokens.length !== 1) {
            return "ERR ARGS";
        }
        return statsReply(store);
    }
    return "ERR CMD";
}

function main() {
    const store = makeStore();
    const history = makeHistory();
    const text = fs.readFileSync(0, "utf8");
    const lines = text.split(/\r?\n/);
    const output = [];
    for (const rawLine of lines) {
        const line = rawLine.trim();
        if (line.length === 0) {
            continue;
        }
        const tokens = tokenize(line);
        if (tokens.length === 0) {
            continue;
        }
        if (tokens[0] === "QUIT") {
            if (tokens.length === 1) {
                break;
            }
            output.push("ERR ARGS");
            continue;
        }
        output.push(handle(tokens, store, history));
    }
    if (output.length > 0) {
        process.stdout.write(output.join("\n") + "\n");
    }
    return 0;
}

main();
