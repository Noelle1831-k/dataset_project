const fs = require("fs");
const parser = require("./parser");
const mutations = require("./mutations");
const query = require("./query");
const ranking = require("./ranking");
const analytics = require("./analytics");
const { Store } = require("./store");
const { History } = require("./history");

function handle(command, rest, store, history) {
    if (command === "SET") {
        const split = parser.splitFirst(rest);
        if (!split.token || !split.rest) {
            return "ERR BAD_ARGS";
        }
        if (!parser.validName(split.token)) {
            return "ERR BAD_NAME";
        }
        return mutations.cmdSet(store, history, split.token, split.rest);
    }
    if (command === "DEL") {
        const split = parser.splitFirst(rest);
        if (!split.token || split.rest) {
            return "ERR BAD_ARGS";
        }
        if (!parser.validName(split.token)) {
            return "ERR BAD_NAME";
        }
        return mutations.cmdDelete(store, history, split.token);
    }
    if (command === "GET") {
        const split = parser.splitFirst(rest);
        if (!split.token || split.rest) {
            return "ERR BAD_ARGS";
        }
        if (!parser.validName(split.token)) {
            return "ERR BAD_NAME";
        }
        return query.cmdGet(store, split.token);
    }
    if (command === "EVAL") {
        if (!rest) {
            return "ERR BAD_ARGS";
        }
        return mutations.cmdEval(store, rest);
    }
    if (command === "STATS") {
        if (rest) {
            return "ERR BAD_ARGS";
        }
        return analytics.cmdStats(store);
    }
    if (command === "TOP") {
        const limit = parser.parseCount(rest);
        if (limit < 0) {
            return "ERR BAD_ARG";
        }
        return ranking.cmdTop(store, limit);
    }
    if (command === "UNDO") {
        if (rest) {
            return "ERR BAD_ARGS";
        }
        if (!history.undo(store)) {
            return "ERR NO_HISTORY";
        }
        return "UNDO OK";
    }
    return "ERR BAD_CMD";
}

function run() {
    const store = new Store();
    const history = new History();
    const lines = fs.readFileSync(0, "utf8").split(/\r?\n/);
    const output = [];
    for (const raw of lines) {
        if (!raw.trim()) {
            continue;
        }
        const split = parser.splitCommand(raw);
        if (split.command === "QUIT") {
            break;
        }
        output.push(handle(split.command, split.rest, store, history));
    }
    if (output.length > 0) {
        process.stdout.write(output.join("\n") + "\n");
    }
}

run();
