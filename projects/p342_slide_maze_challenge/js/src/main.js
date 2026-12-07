"use strict";

const fs = require("fs");
const analytics = require("./analytics");
const history = require("./history");
const mutations = require("./mutations");
const parser = require("./parser");
const query = require("./query");
const ranking = require("./ranking");
const storeModule = require("./store");

function build_emitter() {
    const lines = [];
    return {
        emit(text) {
            lines.push(text);
        },
        finish() {
            if (lines.length > 0) {
                process.stdout.write(lines.join("\n") + "\n");
            }
        },
    };
}

function run_command(maze, text, output) {
    const tokens = parser.splitLine(text);
    if (tokens.length === 0) {
        return true;
    }
    const command = tokens[0];
    const fail = (code) => output.emit("ERR " + code);
    if (command === "QUIT") {
        if (tokens.length === 1) {
            return false;
        }
        fail("ARGS");
        return true;
    }
    if (command === "INIT") {
        if (tokens.length < 2) {
            fail("ARGS");
            return true;
        }
        if (!parser.valid_id(tokens[1])) {
            fail("BAD_ID");
            return true;
        }
        const parsed = parser.parse_init(tokens);
        if (parsed === null) {
            fail("ARGS");
            return true;
        }
        if (maze.find(parsed.id) !== undefined) {
            fail("EXISTS");
            return true;
        }
        const problem = maze.add(parsed.id, parsed.rows, parsed.cols, parsed.cells);
        if (problem !== null) {
            fail(problem);
            return true;
        }
        output.emit("OK INIT " + parsed.id);
        return true;
    }
    if (command === "MOVE") {
        if (tokens.length !== 4) {
            fail("ARGS");
            return true;
        }
        const level = maze.find(tokens[1]);
        const direction = parser.parse_dir(tokens[2]);
        const steps = parser.parse_int(tokens[3], 1, 99);
        if (level === undefined) {
            fail("NO_LEVEL");
        } else if (direction === null) {
            fail("BAD_DIR");
        } else if (steps === null) {
            fail("RANGE");
        } else if (level.status === "SOLVED") {
            fail("SOLVED");
        } else {
            mutations.apply_move(level, direction, steps);
            output.emit(
                `OK MOVE ${level.id} ${level.px} ${level.py} ${level.moves} ${level.score} ${level.status}`
            );
        }
        return true;
    }
    if (command === "UNDO") {
        if (tokens.length !== 2) {
            fail("ARGS");
            return true;
        }
        const level = maze.find(tokens[1]);
        if (level === undefined) {
            fail("NO_LEVEL");
        } else if (!history.undo(level)) {
            fail("NO_HISTORY");
        } else {
            output.emit("OK UNDO " + level.id);
        }
        return true;
    }
    if (command === "STATE") {
        if (tokens.length !== 2) {
            fail("ARGS");
            return true;
        }
        const level = maze.find(tokens[1]);
        if (level === undefined) {
            fail("NO_LEVEL");
        } else {
            output.emit(query.state_line(level));
        }
        return true;
    }
    if (command === "RANK") {
        if (tokens.length !== 2) {
            fail("ARGS");
            return true;
        }
        const topK = parser.parse_int(tokens[1], 1, 100);
        if (topK === null) {
            fail("RANGE");
            return true;
        }
        for (const row of ranking.rank_lines(maze, topK)) {
            output.emit(row);
        }
        return true;
    }
    if (command === "STATS") {
        if (tokens.length !== 1) {
            fail("ARGS");
        } else {
            output.emit(analytics.stats_line(maze));
        }
        return true;
    }
    if (command === "DELETE") {
        if (tokens.length !== 2) {
            fail("ARGS");
            return true;
        }
        if (!maze.delete(tokens[1])) {
            fail("NO_LEVEL");
        } else {
            output.emit("OK DELETE " + tokens[1]);
        }
        return true;
    }
    fail("UNKNOWN");
    return true;
}

function main() {
    const maze = new storeModule.Store();
    const output = build_emitter();
    const lines = fs.readFileSync(0, "utf8").split(/\r?\n/);
    for (const line of lines) {
        if (!run_command(maze, line, output)) {
            break;
        }
    }
    output.finish();
}

main();
