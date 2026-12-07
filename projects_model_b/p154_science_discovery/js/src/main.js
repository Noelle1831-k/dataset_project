"use strict";

const fs = require("fs");
const domain = require("./domain");
const lexer = require("./lexer");
const journalModule = require("./journal");
const metrics = require("./metrics");
const opsModule = require("./ops");
const registryModule = require("./registry");
const search = require("./search");

function processLine(line, registry, engine) {
    const tokens = lexer.tokenize(line);
    const command = tokens[0];
    if (command === "EXIT" || command === "QUIT") return { stop: true, code: null, lines: [] };
    if (!lexer.COMMANDS.has(command)) return { stop: false, code: "CMD", lines: [] };

    if (command === "REGISTER") {
        if (tokens.length !== 4) return { stop: false, code: "ARGS", lines: [] };
        if (!lexer.validId(tokens[1])) return { stop: false, code: "SYNTAX", lines: [] };
        if (!domain.validField(tokens[2])) return { stop: false, code: "FIELD", lines: [] };
        const tier = lexer.parseInteger(tokens[3], 1, 5);
        if (tier === null) return { stop: false, code: "TIER", lines: [] };
        const result = engine.register(tokens[1], tokens[2], tier);
        return { stop: false, code: result.code, lines: result.line ? [result.line] : [] };
    }
    if (command === "RUN") {
        if (tokens.length !== 3) return { stop: false, code: "ARGS", lines: [] };
        if (!lexer.validId(tokens[1])) return { stop: false, code: "SYNTAX", lines: [] };
        const samples = lexer.parseInteger(tokens[2], 1, 200);
        if (samples === null) return { stop: false, code: "RANGE", lines: [] };
        const result = engine.run(tokens[1], samples);
        return { stop: false, code: result.code, lines: result.line ? [result.line] : [] };
    }
    if (command === "UPDATE") {
        if (tokens.length !== 3) return { stop: false, code: "ARGS", lines: [] };
        if (!lexer.validId(tokens[1])) return { stop: false, code: "SYNTAX", lines: [] };
        const tier = lexer.parseInteger(tokens[2], 1, 5);
        if (tier === null) return { stop: false, code: "TIER", lines: [] };
        const result = engine.update(tokens[1], tier);
        return { stop: false, code: result.code, lines: result.line ? [result.line] : [] };
    }
    if (command === "REMOVE" || command === "ROLLBACK") {
        if (tokens.length !== 2) return { stop: false, code: "ARGS", lines: [] };
        if (!lexer.validId(tokens[1])) return { stop: false, code: "SYNTAX", lines: [] };
        const result = command === "REMOVE" ? engine.remove(tokens[1]) : engine.rollback(tokens[1]);
        return { stop: false, code: result.code, lines: result.line ? [result.line] : [] };
    }
    if (command === "FILTER") {
        const allowed = ["field", "status", "min", "sort", "limit"];
        const decoded = lexer.parsePairs(tokens.slice(1), allowed);
        if (!decoded.ok) return { stop: false, code: "ARGS", lines: [] };
        const queryResult = search.buildQuery(decoded.values);
        if (queryResult.code !== null) return { stop: false, code: queryResult.code, lines: [] };
        const filtered = search.filterExperiments(registry, queryResult.query);
        return { stop: false, code: null, lines: search.renderFilter(filtered.total, filtered.rows) };
    }
    if (tokens.length !== 1) return { stop: false, code: "ARGS", lines: [] };
    return { stop: false, code: null, lines: metrics.renderReport(metrics.evaluateMetrics(registry)) };
}

function main() {
    const registry = registryModule.createRegistry();
    const journal = journalModule.createJournal();
    const engine = opsModule.createOperations(registry, journal);
    const input = fs.readFileSync(0, "utf8");
    const lines = input.split(/\r?\n/);
    for (let index = 0; index < lines.length; index += 1) {
        if (lines[index].trim().length === 0) continue;
        const result = processLine(lines[index], registry, engine);
        if (result.stop) break;
        if (result.code !== null) {
            console.log(`ERR ${result.code}`);
        } else {
            for (const output of result.lines) console.log(output);
        }
    }
    return 0;
}

if (require.main === module) {
    process.exitCode = main();
}
