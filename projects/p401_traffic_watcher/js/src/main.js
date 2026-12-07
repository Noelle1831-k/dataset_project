"use strict";

const fs = require("fs");
const analytics = require("./analytics");
const mutations = require("./mutations");
const ranking = require("./ranking");
const { History } = require("./history");
const { intField, splitTokens, validStatus } = require("./parser");
const { Store } = require("./store");

function dispatch(tokens, store, history) {
    const command = tokens[0];
    if (command === "ADD") {
        return mutations.mutateAdd(tokens, store, history);
    }
    if (command === "UPD") {
        return mutations.mutateUpd(tokens, store, history);
    }
    if (command === "DEL") {
        return mutations.mutateDel(tokens, store, history);
    }
    if (command === "OBS") {
        return mutations.mutateObs(tokens, store, history);
    }
    if (command === "TOP") {
        if (tokens.length !== 2 && tokens.length !== 3) {
            return ["ERR SYNTAX"];
        }
        const limit = intField(tokens[1], 1, 1000);
        if (limit.error) {
            return [limit.error];
        }
        const wanted = tokens.length === 3 ? tokens[2] : "ANY";
        if (wanted !== "ANY" && !validStatus(wanted)) {
            return ["ERR SYNTAX"];
        }
        const chosen = ranking.topSegments(store, limit.value, wanted);
        if (chosen.length === 0) {
            return ["NONE"];
        }
        return ranking.buildRankLines(chosen);
    }
    if (command === "STATS") {
        if (tokens.length !== 1) {
            return ["ERR SYNTAX"];
        }
        return [analytics.formatStats(analytics.computeStats(store.allSegments()))];
    }
    if (command === "UNDO") {
        if (tokens.length !== 1) {
            return ["ERR SYNTAX"];
        }
        if (history.isEmpty()) {
            return ["ERR EMPTY"];
        }
        return ["UNDO " + history.undo(store)];
    }
    if (command === "QUIT") {
        return [];
    }
    return ["ERR UNKNOWN"];
}

function run(text) {
    const store = new Store();
    const history = new History();
    const inputLines = text.split(/\r?\n/);
    const output = [];
    for (const rawLine of inputLines) {
        const tokens = splitTokens(rawLine);
        if (tokens.length === 0) {
            continue;
        }
        if (tokens[0] === "QUIT") {
            break;
        }
        const lines = dispatch(tokens, store, history);
        for (const line of lines) {
            output.push(line);
        }
    }
    if (output.length === 0) {
        return "";
    }
    return output.join("\n") + "\n";
}

function main() {
    const text = fs.readFileSync(0, "utf8");
    process.stdout.write(run(text));
    return 0;
}

process.exitCode = main();
