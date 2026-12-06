"use strict";
// BudgetOptimizer CLI entry point: stdin -> stdout line protocol.
const fs = require("fs");
const core = require("./core");

function main() {
    const eng = new core.Engine();
    const buf = fs.readFileSync(0, "utf8");
    const lines = buf.split("\n");
    const out = [];
    for (const raw of lines) {
        const line = raw.trim();
        if (line.length === 0) {
            continue;
        }
        if (line.split(/\s+/)[0] === "QUIT") {
            break;
        }
        const res = eng.run(line);
        if (res !== null) {
            out.push(res);
        }
    }
    if (out.length > 0) {
        process.stdout.write(out.join("\n") + "\n");
    }
}

main();
