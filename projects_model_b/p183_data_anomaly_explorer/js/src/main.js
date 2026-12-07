"use strict";

const fs = require("fs");
const { LexError, decodeId, lexLine, parsePairs } = require("./lexer");
const { computeStats, formatReport } = require("./metrics");
const { createOperationEngine } = require("./ops");
const { filterDatasets, rankDatasets } = require("./search");

function route(engine, command, args) {
    if (command === "REGISTER") return engine.register(args);
    if (command === "UPDATE") return engine.update(args);
    if (command === "REMOVE") return engine.remove(args);
    if (command === "ROLLBACK") return engine.rollback(args);
    if (command === "FILTER") return filterDatasets(engine.registry, args);
    if (command === "RANK") return rankDatasets(engine.registry, args);
    if (command === "REPORT") {
        for (const key of Object.keys(args)) {
            if (key !== "id") throw new LexError("SYNTAX");
        }
        if (!Object.prototype.hasOwnProperty.call(args, "id")) throw new LexError("BAD_ARG");
        const ident = decodeId(args.id);
        const dataset = engine.registry.get(ident);
        if (dataset === null) return ["ERR NOT_FOUND"];
        return formatReport(dataset, computeStats(dataset));
    }
    return ["ERR SYNTAX"];
}

function run(text) {
    const engine = createOperationEngine();
    const sourceLines = text.split("\n");
    for (const raw of sourceLines) {
        if (!raw.trim()) continue;
        try {
            const { command, fields } = lexLine(raw);
            if (command === "EXIT" || command === "QUIT") {
                if (fields.length) console.log("ERR SYNTAX");
                return 0;
            }
            const args = parsePairs(fields);
            const output = route(engine, command, args);
            for (const line of output) console.log(line);
        } catch (error) {
            const code = error instanceof LexError ? error.code : "BAD_ARG";
            console.log(`ERR ${code}`);
        }
    }
    return 0;
}

function main() {
    const input = fs.readFileSync(0, "utf8");
    return run(input);
}

if (require.main === module) {
    process.exitCode = main();
}

module.exports = { route, run, main };
