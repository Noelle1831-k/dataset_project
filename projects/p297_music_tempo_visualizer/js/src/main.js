"use strict";

const fs = require("fs");
const parser = require("./parser");
const storeModule = require("./store");
const mutations = require("./mutations");
const historyModule = require("./history");
const query = require("./query");
const ranking = require("./ranking");
const analytics = require("./analytics");

function run_line(appStore, hist, tokens) {
    const cmd = parser.command_of(tokens);
    const args = tokens.slice(1);
    if (cmd === "LOAD" || cmd === "SAMPLE" || cmd === "SET" || cmd === "DEL") {
        let result;
        if (cmd === "LOAD") {
            result = mutations.do_load(appStore, args);
        } else if (cmd === "SAMPLE") {
            result = mutations.do_sample(appStore, args);
        } else if (cmd === "SET") {
            result = mutations.do_set(appStore, args);
        } else {
            result = mutations.do_del(appStore, args);
        }
        if (result.code !== null) {
            return "ERR " + result.code;
        }
        hist.push(result.inverse);
        return result.text;
    }
    if (cmd === "QUERY") {
        if (args.length !== 3) {
            return "ERR E_ARG";
        }
        const tid = args[0];
        if (!parser.valid_track_id(tid)) {
            return "ERR E_ARG";
        }
        const track = appStore.get(tid);
        if (track === null) {
            return "ERR E_NOENT";
        }
        const low = parser.parse_ms(args[1]);
        const high = parser.parse_ms(args[2]);
        if (low === null || high === null) {
            return "ERR E_ARG";
        }
        if (low > high) {
            return "ERR E_RANGE";
        }
        return query.format_range(tid, query.scan(track, low, high));
    }
    if (cmd === "STATS") {
        if (args.length !== 1) {
            return "ERR E_ARG";
        }
        const tid = args[0];
        if (!parser.valid_track_id(tid)) {
            return "ERR E_ARG";
        }
        const track = appStore.get(tid);
        if (track === null) {
            return "ERR E_NOENT";
        }
        return analytics.format_stats(track);
    }
    if (cmd === "RANK") {
        if (args.length !== 1) {
            return "ERR E_ARG";
        }
        const k = parser.parse_k(args[0]);
        if (k === null) {
            return "ERR E_K";
        }
        return ranking.format_rank(appStore, k);
    }
    if (cmd === "UNDO") {
        if (args.length > 0) {
            return "ERR E_ARG";
        }
        if (hist.empty()) {
            return "ERR E_UNDO";
        }
        const record = hist.pop();
        const label = hist.label_of(record);
        if (!hist.apply(appStore, record)) {
            return "ERR E_UNDO";
        }
        return "OK UNDO " + label;
    }
    return "ERR E_CMD";
}

function run(text) {
    const appStore = new storeModule.Store();
    const hist = new historyModule.History();
    const lines = text.split(/\r?\n/);
    const out = [];
    for (const raw of lines) {
        const tokens = parser.tokenize(raw);
        if (tokens.length === 0) {
            continue;
        }
        const head = tokens[0].toUpperCase();
        if (head === "QUIT") {
            break;
        }
        out.push(run_line(appStore, hist, tokens));
    }
    if (out.length > 0) {
        process.stdout.write(out.join("\n") + "\n");
    }
    return 0;
}

if (require.main === module) {
    const input = fs.readFileSync(0, "utf8");
    run(input);
}

module.exports = { run, run_line };
