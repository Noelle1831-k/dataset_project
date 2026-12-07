"use strict";

const fs = require("fs");
const lexer = require("./lexer");
const metrics = require("./metrics");
const search = require("./search");
const { LexError } = lexer;
const { createOperationEngine } = require("./ops");

function handleInit(engine, pairs) {
    lexer.ensureAllowed(pairs, new Set(["rows", "cols", "level", "colors"]));
    const rows = lexer.inRange(lexer.getInt(pairs, "rows", 6), 4, 8);
    const cols = lexer.inRange(lexer.getInt(pairs, "cols", 6), 4, 8);
    const level = lexer.inRange(lexer.getInt(pairs, "level", 1), 1, 5);
    const colors = lexer.inRange(lexer.getInt(pairs, "colors", 3), 2, 4);
    const board = engine.start(rows, cols, level, colors);
    return [`INIT rows=${rows} cols=${cols} level=${level} colors=${colors} ` +
        `moves=${board.moves} target=${board.target}`];
}

function handleLink(engine, pairs) {
    lexer.ensureAllowed(pairs, new Set(["r1", "c1", "r2", "c2"]));
    const r1 = lexer.getRequired(pairs, "r1") - 1;
    const c1 = lexer.getRequired(pairs, "c1") - 1;
    const r2 = lexer.getRequired(pairs, "r2") - 1;
    const c2 = lexer.getRequired(pairs, "c2") - 1;
    const event = engine.link(r1, c1, r2, c2);
    const lines = [`LINK id=${event.id} color=${event.color} size=${event.size} combo=${event.combo} ` +
        `gain=${event.gain} score=${event.score} moves=${event.moves}`];
    if (event.combo >= 3) lines.push(`ALERT COMBO combo=${event.combo}`);
    if (event.crossed) lines.push(`ALERT TARGET score=${event.score} target=${event.target}`);
    if (event.moves === 0) lines.push("ALERT MOVES_LEFT moves=0");
    return lines;
}

function handleUndo(engine, pairs) {
    lexer.ensureAllowed(pairs, new Set(["n"]));
    const count = lexer.inRange(lexer.getInt(pairs, "n", 1), 1, 100);
    const result = engine.undo(count);
    return [`UNDO count=${result.count} depth=${result.depth} score=${result.score} moves=${result.moves}`];
}

function handleQuery(engine, pairs) {
    const board = engine.requireBoard();
    lexer.ensureAllowed(pairs, new Set(["id", "color", "min_size", "sort", "limit"]));
    let links = engine.registry.allLinks();
    if ("id" in pairs) {
        const chosen = engine.registry.get(pairs.id);
        if (chosen === undefined) throw new LexError("NOT_FOUND");
        links = [chosen];
    }
    const color = "color" in pairs ? lexer.inRange(lexer.getInt(pairs, "color"), 1, board.colors) : null;
    const minSize = "min_size" in pairs ? lexer.inRange(lexer.getInt(pairs, "min_size"), 1, 64) : null;
    const mode = ("sort" in pairs ? pairs.sort : "score").toLowerCase();
    if (!search.isValidSort(mode)) throw new LexError("ARG");
    const limit = lexer.inRange(lexer.getInt(pairs, "limit", 10), 1, 100);
    const filtered = search.filterLinks(links, color, minSize);
    const selected = search.selectLinks(filtered, mode, limit);
    const lines = [`QUERY matched=${filtered.length} returned=${selected.length}`];
    for (const link of selected) {
        lines.push(`CHAIN id=${link.id} color=${link.color} size=${link.size} ` +
            `score=${link.score} combo=${link.combo}`);
    }
    return lines;
}

function dispatch(engine, command, pairs) {
    if (command === "EXIT" || command === "QUIT") {
        lexer.noArgs(pairs);
        return { lines: [], stop: true };
    }
    if (command === "INIT") return { lines: handleInit(engine, pairs), stop: false };
    if (command === "LINK") return { lines: handleLink(engine, pairs), stop: false };
    if (command === "UNDO") return { lines: handleUndo(engine, pairs), stop: false };
    if (command === "QUERY") return { lines: handleQuery(engine, pairs), stop: false };
    if (command === "EVAL") {
        lexer.noArgs(pairs);
        const board = engine.requireBoard();
        const stats = metrics.computeMetrics(engine.registry.allLinks());
        return { lines: metrics.renderEval(board, engine.registry, stats), stop: false };
    }
    if (command === "STATE") {
        lexer.noArgs(pairs);
        const board = engine.requireBoard();
        return { lines: metrics.renderState(board, engine.registry), stop: false };
    }
    throw new LexError("SYNTAX");
}

function main() {
    const engine = createOperationEngine();
    const input = fs.readFileSync(0, "utf8");
    for (const raw of input.split(/\r?\n/)) {
        if (!raw.trim()) continue;
        let result;
        try {
            const parsed = lexer.tokenize(raw);
            result = dispatch(engine, parsed.command, parsed.pairs);
            for (const line of result.lines) console.log(line);
            if (result.stop) break;
        } catch (error) {
            if (error instanceof LexError) console.log("ERR " + error.code);
            else console.log("ERR INTERNAL");
        }
    }
}

main();
