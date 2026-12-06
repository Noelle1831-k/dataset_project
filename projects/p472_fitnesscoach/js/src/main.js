"use strict";

const fs = require("fs");
const { tokenize } = require("./parser");
const { State } = require("./store");
const { cmdEx, cmdUsr, cmdLog, cmdDel } = require("./mutations");
const { cmdUndo } = require("./history");
const { cmdFind } = require("./query");
const { cmdPlan } = require("./ranking");
const { cmdStat } = require("./analytics");

function dispatch(state, tokens) {
    const name = tokens[0];
    if (name === "EX") {
        return cmdEx(state, tokens);
    }
    if (name === "USR") {
        return cmdUsr(state, tokens);
    }
    if (name === "PLAN") {
        return cmdPlan(state, tokens);
    }
    if (name === "LOG") {
        return cmdLog(state, tokens);
    }
    if (name === "DEL") {
        return cmdDel(state, tokens);
    }
    if (name === "UNDO") {
        return cmdUndo(state, tokens);
    }
    if (name === "FIND") {
        return cmdFind(state, tokens);
    }
    if (name === "STAT") {
        return cmdStat(state, tokens);
    }
    return ["ERR CMD"];
}

function run(lines) {
    const state = new State();
    for (let i = 0; i < lines.length; i += 1) {
        const tokens = tokenize(lines[i]);
        if (tokens.length === 0) {
            continue;
        }
        if (tokens[0] === "QUIT") {
            break;
        }
        let output;
        try {
            output = dispatch(state, tokens);
        } catch (error) {
            output = ["ERR CMD"];
        }
        for (let j = 0; j < output.length; j += 1) {
            console.log(output[j]);
        }
    }
}

const data = fs.readFileSync(0, "utf8");
run(data.split(/\r?\n/));
