"use strict";

const fs = require("fs");
const { formatStats } = require("./analytics");
const { History } = require("./history");
const { addVehicle, stepVehicle } = require("./mutations");
const { parseInteger, tokenizeLine } = require("./parser");
const { queryVehicle } = require("./query");
const { formatRank } = require("./ranking");
const { Race } = require("./store");

const COMMANDS = new Set([
    "INIT", "ADD", "STEP", "UNDO", "QUERY", "RANK", "STATS", "QUIT",
]);

function handleInit(race, history, args) {
    if (args.length !== 1) {
        return "ERR ARG_COUNT";
    }
    const trackLength = parseInteger(args[0]);
    if (trackLength === null) {
        return "ERR TYPE";
    }
    if (trackLength < 1 || trackLength > 1000000) {
        return "ERR RANGE";
    }
    if (!history.push(race)) {
        return "ERR HISTORY_FULL";
    }
    race.initialize(trackLength);
    return "OK INIT " + trackLength;
}

function run() {
    const source = fs.readFileSync(0, "utf8");
    const lines = source.split("\n");
    let race = new Race();
    const history = new History();
    for (let lineIndex = 0; lineIndex < lines.length; lineIndex += 1) {
        const tokens = tokenizeLine(lines[lineIndex]);
        if (tokens === null) {
            console.log("ERR LINE");
            continue;
        }
        if (tokens.length === 0) {
            continue;
        }
        const command = tokens[0];
        const args = tokens.slice(1);
        if (!COMMANDS.has(command)) {
            console.log("ERR UNKNOWN_CMD");
            continue;
        }
        if (command === "QUIT") {
            console.log("BYE");
            break;
        }
        if (command === "INIT") {
            console.log(handleInit(race, history, args));
            continue;
        }
        if (!race.initialized) {
            console.log("ERR NO_INIT");
            continue;
        }
        if (command === "ADD") {
            console.log(addVehicle(race, history, args));
        } else if (command === "STEP") {
            console.log(stepVehicle(race, history, args));
        } else if (command === "UNDO") {
            const result = history.undo(args);
            if (result.restored !== null) {
                race = result.restored;
            }
            console.log(result.message);
        } else if (command === "QUERY") {
            console.log(queryVehicle(race, args));
        } else if (command === "RANK") {
            console.log(formatRank(race, args));
        } else if (command === "STATS") {
            if (args.length !== 0) {
                console.log("ERR ARG_COUNT");
            } else {
                console.log(formatStats(race));
            }
        }
    }
    return 0;
}

process.exitCode = run();
