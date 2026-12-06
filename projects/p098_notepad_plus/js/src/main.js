const fs = require("fs");
const parser = require("./parser");
const store = require("./store");
const { History, historyDepth, undo } = require("./history");
const { commandErase, commandOpen, commandReplace, commandWrite } = require("./mutations");
const { searchDoc } = require("./query");
const { formatStats } = require("./analytics");
const { rankDocs } = require("./ranking");

function parseId(token) {
    const value = parser.parseUInt(token);
    if (value === null || value <= 0) {
        return null;
    }
    return value;
}

function dispatch(workspace, history, line) {
    const head = parser.splitHead(line, 1);
    if (!head) {
        return "ERR CMD";
    }
    const command = head.fields[0];
    if (command === "OPEN") {
        const fields = parser.fixedFields(line, 3);
        if (!fields) {
            return "ERR ARG";
        }
        const docId = parseId(fields[1]);
        if (docId === null) {
            return "ERR ID";
        }
        return commandOpen(workspace, history, docId, fields[2]);
    }
    if (command === "WRITE") {
        const parsed = parser.splitHead(line, 3);
        if (!parsed) {
            return "ERR ARG";
        }
        const docId = parseId(parsed.fields[1]);
        if (docId === null) {
            return "ERR ID";
        }
        const pos = parser.parseUInt(parsed.fields[2]);
        if (pos === null) {
            return "ERR ARG";
        }
        return commandWrite(workspace, history, docId, pos, parsed.rest);
    }
    if (command === "ERASE") {
        const fields = parser.fixedFields(line, 3);
        if (!fields) {
            return "ERR ARG";
        }
        const docId = parseId(fields[1]);
        if (docId === null) {
            return "ERR ID";
        }
        const pos = parser.parseUInt(fields[2]);
        if (pos === null) {
            return "ERR ARG";
        }
        return commandErase(workspace, history, docId, pos);
    }
    if (command === "REPLACE") {
        const fields = parser.fixedFields(line, 6);
        if (!fields) {
            return "ERR ARG";
        }
        const docId = parseId(fields[1]);
        if (docId === null) {
            return "ERR ID";
        }
        const start = parser.parseUInt(fields[2]);
        const end = parser.parseUInt(fields[3]);
        if (start === null || end === null) {
            return "ERR ARG";
        }
        return commandReplace(workspace, history, docId, start, end, fields[4], fields[5]);
    }
    if (command === "SEARCH") {
        const fields = parser.fixedFields(line, 3);
        if (!fields) {
            return "ERR ARG";
        }
        const docId = parseId(fields[1]);
        if (docId === null) {
            return "ERR ID";
        }
        const doc = store.findDoc(workspace, docId);
        if (!doc) {
            return "ERR NOENT";
        }
        if (fields[2] === "") {
            return "ERR EMPTY";
        }
        const found = searchDoc(doc, fields[2]);
        return "OK SEARCH " + docId + " " + found.total + " " + found.line + " " + found.col;
    }
    if (command === "STATS") {
        const fields = parser.fixedFields(line, 2);
        if (!fields) {
            return "ERR ARG";
        }
        const docId = parseId(fields[1]);
        if (docId === null) {
            return "ERR ID";
        }
        const doc = store.findDoc(workspace, docId);
        if (!doc) {
            return "ERR NOENT";
        }
        return formatStats(doc);
    }
    if (command === "RANK") {
        const fields = parser.fixedFields(line, 2);
        if (!fields) {
            return "ERR ARG";
        }
        const limit = parser.parseUInt(fields[1]);
        if (limit === null || limit <= 0) {
            return "ERR RANK";
        }
        const rows = rankDocs(workspace, limit);
        const output = ["OK RANK " + rows.length];
        for (const row of rows) {
            output.push(row.docId + " " + row.score + " " + row.title);
        }
        return output.join("\n");
    }
    if (command === "UNDO") {
        const fields = parser.fixedFields(line, 2);
        if (!fields) {
            return "ERR ARG";
        }
        const steps = parser.parseUInt(fields[1]);
        if (steps === null || steps <= 0) {
            return "ERR ARG";
        }
        if (historyDepth(history) === 0) {
            return "ERR UNDO";
        }
        return "OK UNDO " + undo(workspace, history, steps);
    }
    return "ERR CMD";
}

function runEngine() {
    const workspace = new store.Workspace();
    const history = new History();
    const raw = fs.readFileSync(0, "utf8");
    const lines = raw.split("\n");
    for (const source of lines) {
        const line = parser.stripEol(source);
        if (parser.lineBlank(line)) {
            continue;
        }
        const head = parser.splitHead(line, 1);
        if (head && head.fields[0] === "QUIT") {
            if (!parser.fixedFields(line, 1)) {
                console.log("ERR ARG");
                continue;
            }
            break;
        }
        console.log(dispatch(workspace, history, line));
    }
}

if (require.main === module) {
    runEngine();
}

module.exports = { parseId, dispatch, runEngine };
