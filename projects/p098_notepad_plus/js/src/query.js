function countOccurrences(text, needle) {
    if (needle.length === 0) {
        return 0;
    }
    let total = 0;
    let start = 0;
    while (true) {
        const hit = text.indexOf(needle, start);
        if (hit < 0) {
            break;
        }
        total += 1;
        start = hit + needle.length;
    }
    return total;
}

function replaceAll(text, needle, replacement) {
    if (needle.length === 0) {
        return { text, count: 0 };
    }
    let output = "";
    let start = 0;
    let total = 0;
    while (true) {
        const hit = text.indexOf(needle, start);
        if (hit < 0) {
            output += text.slice(start);
            break;
        }
        output += text.slice(start, hit) + replacement;
        total += 1;
        start = hit + needle.length;
    }
    return { text: output, count: total };
}

function searchDoc(doc, needle) {
    let total = 0;
    let line = -1;
    let col = -1;
    for (let index = 0; index < doc.lines.length; index += 1) {
        const text = doc.lines[index];
        const hits = countOccurrences(text, needle);
        total += hits;
        if (hits > 0 && line < 0) {
            line = index + 1;
            col = text.indexOf(needle) + 1;
        }
    }
    return { total, line, col };
}

module.exports = { countOccurrences, replaceAll, searchDoc };
