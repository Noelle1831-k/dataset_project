"use strict";

const fs = require("fs");
const parser = require("./parser");
const data = require("./store");
const mutations = require("./mutations");
const history = require("./history");
const analytics = require("./analytics");
const ranking = require("./ranking");

function runReport(st, parts) {
    if (parts.length < 2) {
        return ["ERR E_ARGS"];
    }
    const mode = parts[1];
    if (mode === "TOP") {
        if (parts.length !== 4) {
            return ["ERR E_ARGS"];
        }
        const kind = parts[2];
        if (!mutations.kindValid(kind)) {
            return ["ERR E_KIND"];
        }
        const limit = parser.parseInteger(parts[3]);
        if (limit === null) {
            return ["ERR E_ARGS"];
        }
        if (limit < 1 || limit > 50) {
            return ["ERR E_TOP"];
        }
        return ranking.topReport(st, kind, limit);
    }
    if (mode === "ALL") {
        if (parts.length !== 2) {
            return ["ERR E_ARGS"];
        }
        return analytics.reportAll(st);
    }
    if (parts.length !== 2) {
        return ["ERR E_ARGS"];
    }
    const mid = parts[1];
    if (!parser.isMemberId(mid)) {
        return ["ERR E_ID"];
    }
    return analytics.reportMember(st, mid);
}

function dispatch(st, parts) {
    const command = parts[0];
    if (command === "MEMBER") {
        if (parts.length < 2) {
            return "ERR E_ARGS";
        }
        const sub = parts[1];
        if (sub === "ADD") {
            return mutations.memberAdd(st, parts);
        }
        if (sub === "SET") {
            return mutations.memberSet(st, parts);
        }
        if (sub === "DEL") {
            return mutations.memberDel(st, parts);
        }
        return "ERR E_CMD";
    }
    if (command === "VITAL") {
        return mutations.vitalAdd(st, parts);
    }
    if (command === "GOAL") {
        return mutations.goalSet(st, parts);
    }
    if (command === "EVENT") {
        return mutations.eventAdd(st, parts);
    }
    if (command === "COMPLETE") {
        return mutations.eventComplete(st, parts);
    }
    if (command === "UNDO") {
        if (parts.length !== 1) {
            return "ERR E_ARGS";
        }
        return history.undoLast(st);
    }
    if (command === "REPORT") {
        return runReport(st, parts);
    }
    return "ERR E_CMD";
}

function executeLine(st, line) {
    if (line.trim() === "QUIT") {
        return { active: false, lines: [] };
    }
    const parts = parser.tokenize(line);
    if (parts.length === 0) {
        return { active: true, lines: [] };
    }
    const result = dispatch(st, parts);
    if (Array.isArray(result)) {
        return { active: true, lines: result };
    }
    return { active: true, lines: [result] };
}

function main() {
    const st = data.newStore();
    const input = fs.readFileSync(0, "utf8");
    const lines = input.split(/\r?\n/);
    for (const raw of lines) {
        const outcome = executeLine(st, raw);
        if (!outcome.active) {
            break;
        }
        for (const line of outcome.lines) {
            console.log(line);
        }
    }
}

main();
