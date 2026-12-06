const MAX_INT = 2147483647;

function stripEol(raw) {
    let text = raw;
    if (text.endsWith("\n")) {
        text = text.slice(0, -1);
    }
    if (text.endsWith("\r")) {
        text = text.slice(0, -1);
    }
    return text;
}

function lineBlank(line) {
    return line.trim() === "";
}

function splitHead(line, count) {
    let pos = 0;
    const size = line.length;
    while (pos < size && (line[pos] === " " || line[pos] === "\t")) {
        pos += 1;
    }
    const fields = [];
    while (fields.length < count) {
        if (pos >= size) {
            return null;
        }
        const start = pos;
        while (pos < size && line[pos] !== " " && line[pos] !== "\t") {
            pos += 1;
        }
        fields.push(line.slice(start, pos));
        if (fields.length < count) {
            while (pos < size && (line[pos] === " " || line[pos] === "\t")) {
                pos += 1;
            }
        }
    }
    if (pos < size) {
        pos += 1;
    }
    return { fields, rest: line.slice(pos) };
}

function parseUInt(token) {
    if (token.length === 0) {
        return null;
    }
    for (let i = 0; i < token.length; i += 1) {
        if (token[i] < "0" || token[i] > "9") {
            return null;
        }
    }
    const value = Number(token);
    if (value > MAX_INT) {
        return null;
    }
    return value;
}

function fixedFields(line, count) {
    const parsed = splitHead(line, count);
    if (!parsed) {
        return null;
    }
    if (parsed.rest.trim() !== "") {
        return null;
    }
    return parsed.fields;
}

module.exports = { MAX_INT, stripEol, lineBlank, splitHead, parseUInt, fixedFields };
