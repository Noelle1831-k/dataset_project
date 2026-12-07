"use strict";

const fs = require("fs");
const { tokenize, parseIntBounded } = require("./parser");
const { Store } = require("./store");
const { applyMutation } = require("./mutations");
const { History, undoLast } = require("./history");
const { blendColor, formatListing } = require("./query");
const { formatTop } = require("./ranking");
const { formatStats } = require("./analytics");

const MUTATIONS = ["ADD", "SET", "DEL"];

function execute(store, history, tokens) {
    const command = tokens[0];
    if (MUTATIONS.includes(command)) {
        const snapshot = store.clone();
        const reply = applyMutation(store, tokens);
        if (reply.startsWith("OK ")) {
            history.push(snapshot);
        }
        return [reply];
    }
    if (command === "UNDO") {
        if (tokens.length !== 1) {
            throw new Error("ARGS");
        }
        return [undoLast(store, history)];
    }
    if (command === "BLEND") {
        if (tokens.length !== 2) {
            throw new Error("ARGS");
        }
        const pos = parseIntBounded(tokens[1], 0, 1000);
        const color = blendColor(store, pos);
        if (color === null) {
            return ["ERR EMPTY"];
        }
        return ["OK BLEND " + color.join(" ")];
    }
    if (command === "LIST") {
        if (tokens.length !== 1) {
            throw new Error("ARGS");
        }
        return formatListing(store);
    }
    if (command === "TOP") {
        if (tokens.length !== 2) {
            throw new Error("ARGS");
        }
        const count = parseIntBounded(tokens[1], 1, 50);
        return formatTop(store, count);
    }
    if (command === "STATS") {
        if (tokens.length !== 1) {
            throw new Error("ARGS");
        }
        return [formatStats(store)];
    }
    return ["ERR CMD"];
}

function run() {
    const source = fs.readFileSync(0, "utf8");
    const store = new Store();
    const history = new History();
    const output = [];
    const lines = source.split(/\r?\n/);
    for (const rawLine of lines) {
        const tokens = tokenize(rawLine);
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
        let result;
        try {
            result = execute(store, history, tokens);
        } catch (error) {
            result = ["ERR " + (error.code || "ARGS")];
        }
        for (const line of result) {
            output.push(line);
        }
    }
    if (output.length > 0) {
        process.stdout.write(output.join("\n") + "\n");
    }
}

run();
