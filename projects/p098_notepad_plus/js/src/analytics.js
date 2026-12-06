const { scoreDoc } = require("./ranking");

function docStats(doc) {
    let chars = 0;
    let words = 0;
    let longest = 0;
    let indent = 0;
    let empty = 0;
    for (const text of doc.lines) {
        chars += text.length;
        const trimmed = text.trim();
        if (trimmed !== "") {
            words += trimmed.split(/\s+/).length;
        }
        if (text.length > longest) {
            longest = text.length;
        }
        if (text.length === 0) {
            empty += 1;
        } else if (text[0] === " " || text[0] === "\t") {
            indent += 1;
        }
    }
    return {
        lines: doc.lines.length,
        chars,
        words,
        longest,
        indent,
        empty,
        score: scoreDoc(doc),
    };
}

function formatStats(doc) {
    const stats = docStats(doc);
    let output = "STATS " + doc.docId;
    output += " lines=" + stats.lines + " chars=" + stats.chars;
    output += " words=" + stats.words + " longest=" + stats.longest;
    output += " indent=" + stats.indent + " empty=" + stats.empty;
    output += " score=" + stats.score;
    return output;
}

module.exports = { docStats, formatStats };
