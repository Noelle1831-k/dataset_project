"use strict";

const fs = require("fs");
const { Store } = require("./store");
const { History } = require("./history");
const { addAsset, updateAsset, deleteAsset, undoCommands } = require("./mutations");
const { queryAssets } = require("./query");
const { rankAssets } = require("./ranking");
const { statsCommand } = require("./analytics");

function dispatch(store, history, tokens) {
    const command = tokens[0].toUpperCase();
    const args = tokens.slice(1);
    if (command === "ADD") {
        return addAsset(store, history, args);
    }
    if (command === "UPDATE") {
        return updateAsset(store, history, args);
    }
    if (command === "DELETE") {
        return deleteAsset(store, history, args);
    }
    if (command === "UNDO") {
        return undoCommands(store, history, args);
    }
    if (command === "QUERY") {
        return queryAssets(store, args);
    }
    if (command === "RANK") {
        return rankAssets(store, args);
    }
    if (command === "STATS") {
        return statsCommand(store, args);
    }
    return ["ERR CMD"];
}

function runStream(text) {
    const store = new Store();
    const history = new History();
    const output = [];
    const sourceLines = text.split(/\r?\n/);
    for (const rawLine of sourceLines) {
        const trimmed = rawLine.trim();
        if (trimmed.length === 0) {
            continue;
        }
        const tokens = trimmed.split(/\s+/);
        if (tokens[0].toUpperCase() === "QUIT") {
            break;
        }
        let lines;
        try {
            lines = dispatch(store, history, tokens);
        } catch (error) {
            lines = ["ERR ARG"];
        }
        for (const line of lines) {
            output.push(line);
        }
    }
    return output;
}

function main() {
    const text = fs.readFileSync(0, "utf8");
    const lines = runStream(text);
    for (const line of lines) {
        console.log(line);
    }
}

main();

module.exports = { dispatch, runStream };
