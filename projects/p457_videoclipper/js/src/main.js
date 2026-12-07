"use strict";

const fs = require("fs");
const analytics = require("./analytics");
const mutations = require("./mutations");
const parser = require("./parser");
const query = require("./query");
const ranking = require("./ranking");
const storeModule = require("./store");
const history = require("./history");

function dispatch(book, tokens) {
    if (tokens.length === 0) {
        return { alive: true, lines: [] };
    }
    const command = parser.commandName(tokens[0]);
    if (command === "ADD") {
        if (tokens.length !== 5) {
            return { alive: true, lines: ["ERR ARG"] };
        }
        return { alive: true, lines: [mutations.addClip(book, tokens[1], tokens[2], tokens[3], tokens[4])] };
    }
    if (command === "TRIM") {
        if (tokens.length !== 4) {
            return { alive: true, lines: ["ERR ARG"] };
        }
        return { alive: true, lines: [mutations.trimClip(book, tokens[1], tokens[2], tokens[3])] };
    }
    if (command === "DELETE") {
        if (tokens.length !== 2) {
            return { alive: true, lines: ["ERR ARG"] };
        }
        return { alive: true, lines: [mutations.deleteClip(book, tokens[1])] };
    }
    if (command === "UNDO") {
        if (tokens.length !== 2) {
            return { alive: true, lines: ["ERR ARG"] };
        }
        const steps = parser.parseIntStrict(tokens[1]);
        if (steps === null) {
            return { alive: true, lines: ["ERR ARG"] };
        }
        if (history.undo(book, steps)) {
            return { alive: true, lines: ["OK " + String(steps)] };
        }
        return { alive: true, lines: ["ERR UNDO"] };
    }
    if (command === "LIST") {
        if (tokens.length !== 3) {
            return { alive: true, lines: ["ERR ARG"] };
        }
        return { alive: true, lines: query.listClips(book, tokens[1], tokens[2]) };
    }
    if (command === "RANK") {
        if (tokens.length !== 2) {
            return { alive: true, lines: ["ERR ARG"] };
        }
        return { alive: true, lines: ranking.rankedLines(book, tokens[1]) };
    }
    if (command === "STATS") {
        if (tokens.length !== 1) {
            return { alive: true, lines: ["ERR ARG"] };
        }
        return { alive: true, lines: [analytics.statsLine(book)] };
    }
    if (command === "QUIT") {
        if (tokens.length !== 1) {
            return { alive: true, lines: ["ERR ARG"] };
        }
        return { alive: false, lines: [] };
    }
    return { alive: true, lines: ["ERR CMD"] };
}

function run(text) {
    const book = new storeModule.Store();
    const rows = text.split(/\r?\n/);
    for (const rawLine of rows) {
        const tokens = parser.tokenize(rawLine);
        if (tokens.length === 0) {
            continue;
        }
        const result = dispatch(book, tokens);
        for (const line of result.lines) {
            console.log(line);
        }
        if (!result.alive) {
            break;
        }
    }
    return 0;
}

const input = fs.readFileSync(0, "utf8");
process.exitCode = run(input);
