"use strict";

// TimeOptimizer CLI: stdin line protocol dispatcher and execution loop.

const fs = require("fs");
const parser = require("./parser");
const storeModule = require("./store");
const mutations = require("./mutations");
const historyModule = require("./history");
const query = require("./query");
const ranking = require("./ranking");
const analytics = require("./analytics");

function handleUndo(store, undoStack, raw) {
    if (raw.length !== 0) {
        return ["ERR SYNTAX"];
    }
    if (!undoStack.canUndo()) {
        return ["ERR EMPTY"];
    }
    undoStack.undo(store);
    return ["OK UNDO"];
}

function runCommand(store, undoStack, line) {
    const tokens = parser.tokenize(line);
    if (tokens.length === 0) {
        return [];
    }
    const command = tokens[0].toUpperCase();
    const raw = tokens.slice(1);
    if (command === "ADD") {
        return [mutations.addTask(store, undoStack, raw)];
    }
    if (command === "UPD") {
        return [mutations.updateTask(store, undoStack, raw)];
    }
    if (command === "DEL") {
        return [mutations.deleteTask(store, undoStack, raw)];
    }
    if (command === "UNDO") {
        return handleUndo(store, undoStack, raw);
    }
    if (command === "PLAN") {
        return ranking.handlePlan(store, raw);
    }
    if (command === "RANK") {
        return ranking.handleRank(store, raw);
    }
    if (command === "QUERY") {
        return query.handleQuery(store, raw);
    }
    if (command === "STATS") {
        return analytics.handleStats(store, raw);
    }
    if (command === "LIST") {
        return query.handleList(store, raw);
    }
    return ["ERR SYNTAX"];
}

function main() {
    const text = fs.readFileSync(0, "utf8");
    const store = new storeModule.Store();
    const undoStack = new historyModule.History();
    const output = [];
    const lines = text.split("\n");
    for (const line of lines) {
        const stripped = line.trim();
        if (stripped === "") {
            continue;
        }
        if (stripped.toUpperCase() === "QUIT") {
            break;
        }
        const rows = runCommand(store, undoStack, stripped);
        for (const row of rows) {
            output.push(row);
        }
    }
    if (output.length > 0) {
        process.stdout.write(output.join("\n") + "\n");
    }
}

main();
