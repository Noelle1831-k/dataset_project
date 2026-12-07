"use strict";

const fs = require("fs");
const { Engine } = require("./store");
const { tokenize } = require("./parser");
const { commandCanvas, commandErase, commandPlace, commandTile } = require("./mutations");
const { commandUndo } = require("./history");
const { commandRank } = require("./ranking");
const { commandStats } = require("./analytics");

function dispatch(state, line) {
    const tokens = tokenize(line);
    if (tokens.length === 0) {
        return [];
    }
    const command = tokens[0].toUpperCase();
    const args = tokens.slice(1);
    if (command === "CANVAS") {
        return commandCanvas(state, args);
    }
    if (command === "TILE") {
        return commandTile(state, args);
    }
    if (command === "PLACE") {
        return commandPlace(state, args);
    }
    if (command === "ERASE") {
        return commandErase(state, args);
    }
    if (command === "UNDO") {
        return commandUndo(state, args);
    }
    if (command === "RANK") {
        return commandRank(state, args);
    }
    if (command === "STATS") {
        return commandStats(state, args);
    }
    return ["ERR UNKNOWN_CMD"];
}

function run(text, writeLine) {
    const state = new Engine();
    const lines = text.split(/\r?\n/);
    for (const raw of lines) {
        const line = raw.trim();
        if (line.length === 0 || line.startsWith("#")) {
            continue;
        }
        if (line.toUpperCase() === "QUIT") {
            break;
        }
        let output;
        try {
            output = dispatch(state, line);
        } catch (error) {
            output = ["ERR INTERNAL"];
        }
        for (const record of output) {
            writeLine(record);
        }
    }
}

function main() {
    const input = fs.readFileSync(0, "utf8");
    run(input, (record) => console.log(record));
}

if (require.main === module) {
    main();
}

module.exports = { dispatch, run, main };
