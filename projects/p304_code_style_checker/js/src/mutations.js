const parser = require("./parser");
const { CodeFile } = require("./store");

const ADD_ARITY = 7;
const UPDATE_ARITY = 6;

function rangeFields(values, specs) {
    if (values.length !== specs.length) {
        return null;
    }
    const parsed = [];
    for (let index = 0; index < values.length; index += 1) {
        const limits = specs[index];
        const number = parser.parseStrictInt(values[index], limits[0], limits[1]);
        if (number === null) {
            return null;
        }
        parsed.push(number);
    }
    return parsed;
}

function addFile(store, history, args) {
    if (parser.parseTail(args, ADD_ARITY) === null) {
        return "ERR PARSE";
    }
    const fileId = args[0];
    if (!parser.validId(fileId)) {
        return "ERR ARG";
    }
    const lang = parser.parseLang(args[1]);
    const metrics = rangeFields(args.slice(2), [[1, 100000], [0, 16], [0, 50], [0, 100], [0, 99]]);
    if (lang === null || metrics === null) {
        return "ERR ARG";
    }
    if (store.contains(fileId)) {
        return "ERR DUP";
    }
    const record = new CodeFile(fileId, lang, metrics[0], metrics[1], metrics[2], metrics[3], metrics[4]);
    if (!store.add(record)) {
        return "ERR CAP";
    }
    history.record("add", fileId, null);
    return "OK ADD " + fileId;
}

function updateFile(store, history, args) {
    if (parser.parseTail(args, UPDATE_ARITY) === null) {
        return "ERR PARSE";
    }
    const fileId = args[0];
    if (!parser.validId(fileId)) {
        return "ERR ARG";
    }
    const record = store.get(fileId);
    if (record === undefined) {
        return "ERR NOTFOUND";
    }
    const metrics = rangeFields(args.slice(1), [[1, 100000], [0, 16], [0, 50], [0, 100], [0, 99]]);
    if (metrics === null) {
        return "ERR ARG";
    }
    const before = record.clone();
    record.restore([record.lang, metrics[0], metrics[1], metrics[2], metrics[3], metrics[4]]);
    history.record("update", fileId, before);
    return "OK UPDATE " + fileId;
}

function deleteFile(store, history, args) {
    if (parser.parseTail(args, 1) === null) {
        return "ERR PARSE";
    }
    const fileId = args[0];
    if (!parser.validId(fileId)) {
        return "ERR ARG";
    }
    const record = store.get(fileId);
    if (record === undefined) {
        return "ERR NOTFOUND";
    }
    const before = record.clone();
    store.remove(fileId);
    history.record("del", fileId, before);
    return "OK DEL " + fileId;
}

module.exports = { addFile, updateFile, deleteFile };
