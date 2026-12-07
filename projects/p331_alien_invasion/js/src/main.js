"use strict";

const fs = require("fs");
const { buildStats } = require("./analytics");
const { UndoStack, undo } = require("./history");
const { advance, deploy, fire, initialize } = require("./mutations");
const { commandName, tokenize } = require("./parser");
const { query } = require("./query");
const { Game } = require("./store");

const MUTATING = new Set(["DEPLOY", "FIRE", "ADVANCE"]);

function runLine(game, stack, line) {
    const tokens = tokenize(line);
    if (tokens.length === 0) {
        return "";
    }
    const command = commandName(tokens);
    if (command === "QUIT") {
        if (tokens.length !== 1) {
            return "ERR ARG";
        }
        return null;
    }
    if (command === "INIT") {
        const result = initialize(game, tokens);
        if (result.startsWith("OK ")) {
            stack.clear();
        }
        return result;
    }
    if (!game.initialized) {
        return "ERR NOINIT";
    }
    if (MUTATING.has(command)) {
        const before = stack.capture(game);
        let result = "";
        if (command === "DEPLOY") {
            result = deploy(game, tokens);
        } else if (command === "FIRE") {
            result = fire(game, tokens);
        } else {
            result = advance(game, tokens);
        }
        if (result.startsWith("OK ")) {
            stack.push(before);
        }
        return result;
    }
    if (command === "UNDO") {
        if (tokens.length !== 1) {
            return "ERR ARG";
        }
        return undo(game, stack);
    }
    if (command === "QUERY") {
        return query(game, tokens);
    }
    if (command === "STATS") {
        if (tokens.length !== 1) {
            return "ERR ARG";
        }
        return buildStats(game);
    }
    return "ERR CMD";
}

function main() {
    const game = new Game();
    const stack = new UndoStack(32);
    const input = fs.readFileSync(0, "utf8");
    const lines = input.split(/\r?\n/);
    for (const line of lines) {
        const output = runLine(game, stack, line);
        if (output === null) {
            break;
        }
        if (output.length > 0) {
            console.log(output);
        }
    }
    return 0;
}

if (require.main === module) {
    process.exitCode = main();
}

module.exports = { runLine, main };
