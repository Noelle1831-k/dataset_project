const fs = require("fs");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createEngine } = require("./ops");
const { tokenize, parsePairs, requireKeys } = require("./lexer");
const { formatNode, buildReport } = require("./metrics");
const { runFilter } = require("./search");

function handleCommand(tokens, registry, journal, engine) {
    const command = tokens[0].toUpperCase();
    if (command === "EXIT" || command === "QUIT") {
        return { lines: [], stop: true };
    }
    const pairs = parsePairs(tokens.slice(1));
    let lines;
    if (command === "REGISTER") {
        lines = engine.register(pairs);
    } else if (command === "UPDATE") {
        lines = engine.update(pairs);
    } else if (command === "REMOVE") {
        lines = engine.remove(pairs);
    } else if (command === "INSPECT") {
        requireKeys(pairs, ["id"], ["id"]);
        const node = registry.get(pairs.id);
        lines = node === undefined ? ["ERR NOT_FOUND"] : [formatNode(node, journal.getVersion())];
    } else if (command === "FILTER") {
        lines = runFilter(registry, pairs);
    } else if (command === "REPORT") {
        requireKeys(pairs, [], []);
        lines = [buildReport(registry.allNodes(), journal.getVersion())];
    } else if (command === "ROLLBACK") {
        lines = engine.rollback(pairs);
    } else {
        lines = ["ERR UNKNOWN_CMD"];
    }
    return { lines, stop: false };
}

function main() {
    const registry = createRegistry();
    const journal = createJournal();
    const engine = createEngine(registry, journal);
    const input = fs.readFileSync(0, "utf8");
    const rows = input.split(/\r?\n/);
    let index = 0;
    while (index < rows.length) {
        const line = rows[index].trim();
        index += 1;
        if (line.length === 0) {
            continue;
        }
        try {
            const result = handleCommand(tokenize(line), registry, journal, engine);
            for (const text of result.lines) {
                console.log(text);
            }
            if (result.stop) {
                break;
            }
        } catch (error) {
            const code = error && typeof error.code === "string" ? error.code : "INTERNAL";
            console.log(`ERR ${code}`);
        }
    }
}

main();
