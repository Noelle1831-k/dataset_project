const fs = require("fs");
const analytics = require("./analytics");
const { History, undoLast } = require("./history");
const mutations = require("./mutations");
const parser = require("./parser");
const query = require("./query");
const ranking = require("./ranking");
const { Store } = require("./store");

function dispatch(state, history, tokens) {
    const command = tokens[0].toUpperCase();
    const args = tokens.slice(1);
    if (command === "ADD") {
        return [mutations.addFile(state, history, args)];
    }
    if (command === "UPDATE") {
        return [mutations.updateFile(state, history, args)];
    }
    if (command === "DEL") {
        return [mutations.deleteFile(state, history, args)];
    }
    if (command === "CHECK") {
        if (args.length !== 1) {
            return ["ERR PARSE"];
        }
        const fileId = args[0];
        if (!parser.validId(fileId)) {
            return ["ERR ARG"];
        }
        const record = state.get(fileId);
        if (record === undefined) {
            return ["ERR NOTFOUND"];
        }
        const [score, grade, issues] = analytics.evaluate(record);
        return [`CHECK ${fileId} ${score} ${grade} ${issues}`];
    }
    if (command === "RANK") {
        if (args.length !== 3) {
            return ["ERR PARSE"];
        }
        const langFilter = parser.parseLangFilter(args[0]);
        const limit = parser.parseStrictInt(args[1], 0, 1000);
        const minimum = parser.parseStrictInt(args[2], 0, 100);
        if (langFilter === null || limit === null || minimum === null) {
            return ["ERR ARG"];
        }
        return ranking.rankLines(state, langFilter, limit, minimum);
    }
    if (command === "STATS") {
        if (args.length !== 1) {
            return ["ERR PARSE"];
        }
        const langFilter = parser.parseLangFilter(args[0]);
        if (langFilter === null) {
            return ["ERR ARG"];
        }
        return [analytics.statistics(state, langFilter, query.select)];
    }
    if (command === "UNDO") {
        if (args.length !== 0) {
            return ["ERR PARSE"];
        }
        return [undoLast(state, history)];
    }
    return ["ERR PARSE"];
}

function execute(text) {
    const lines = [];
    const state = new Store();
    const history = new History();
    for (const raw of text.split(/\r?\n/)) {
        const tokens = parser.tokenize(raw);
        if (tokens.length === 0) {
            continue;
        }
        if (tokens[0].toUpperCase() === "QUIT") {
            break;
        }
        try {
            lines.push(...dispatch(state, history, tokens));
        } catch (error) {
            lines.push("ERR INTERNAL");
        }
    }
    return lines;
}

function main() {
    const text = fs.readFileSync(0, "utf8");
    for (const line of execute(text)) {
        console.log(line);
    }
}

main();
