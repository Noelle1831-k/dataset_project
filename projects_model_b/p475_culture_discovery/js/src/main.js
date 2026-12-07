"use strict";
const fs = require("fs");
const { LexError, parseLine } = require("./lexer");
const { createOperationEngine } = require("./ops");
const { buildReport, renderSearch } = require("./metrics");
const { runSearch } = require("./search");

function dispatch(engine, command, fields) {
    if (command === "REGISTER") {
        const result = engine.register(fields);
        return { lines: [result.ok ? result.message : `ERR ${result.code}`], stop: false };
    }
    if (command === "UPDATE") {
        const result = engine.update(fields);
        return { lines: [result.ok ? result.message : `ERR ${result.code}`], stop: false };
    }
    if (command === "REMOVE") {
        const result = engine.remove(fields);
        return { lines: [result.ok ? result.message : `ERR ${result.code}`], stop: false };
    }
    if (command === "ROLLBACK") {
        const result = engine.rollback(fields);
        return { lines: [result.ok ? result.message : `ERR ${result.code}`], stop: false };
    }
    if (command === "SEARCH") {
        const result = runSearch(engine.registry, fields);
        return { lines: result.ok ? renderSearch(result.matched, result.rows) : ["ERR BAD_ARG"], stop: false };
    }
    if (command === "REPORT") {
        const result = buildReport(engine.registry, fields);
        return { lines: result.ok ? result.lines : ["ERR BAD_ARG"], stop: false };
    }
    if (command === "EXIT" || command === "QUIT") {
        if (Object.keys(fields).length > 0) {
            return { lines: ["ERR BAD_ARG"], stop: false };
        }
        return { lines: [], stop: true };
    }
    return { lines: ["ERR UNKNOWN"], stop: false };
}

function routeLine(engine, line) {
    try {
        const parsed = parseLine(line);
        if (parsed.command === "") {
            return { lines: [], stop: false };
        }
        return dispatch(engine, parsed.command, parsed.fields);
    } catch (error) {
        if (error instanceof LexError) {
            return { lines: ["ERR BAD_ARG"], stop: false };
        }
        return { lines: ["ERR BAD_ARG"], stop: false };
    }
}

function main() {
    const engine = createOperationEngine();
    const input = fs.readFileSync(0, "utf8");
    const sourceLines = input.split(/\r?\n/);
    for (const raw of sourceLines) {
        if (raw.trim() === "") {
            continue;
        }
        const result = routeLine(engine, raw);
        if (result.lines.length > 0) {
            process.stdout.write(result.lines.join("\n") + "\n");
        }
        if (result.stop) {
            break;
        }
    }
    return 0;
}

if (require.main === module) {
    process.exitCode = main();
}

module.exports = { dispatch, routeLine, main };
