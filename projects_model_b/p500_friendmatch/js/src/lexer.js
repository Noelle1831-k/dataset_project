class LexError extends Error {}
function tokenize(line) {
  return line.trim().split(/\s+/);
}
function decodeWord(text, low = 2, high = 12) {
  const word = text.toLowerCase();
  if (word.length < low || word.length > high) throw new LexError("BAD_ARG");
  if (!/^[a-z0-9-]+$/.test(word)) throw new LexError("BAD_ARG");
  return word;
}
function decodeId(text) {
  if (!/^[A-Za-z0-9_]{2,12}$/.test(text)) throw new LexError("BAD_ARG");
  return text;
}
function decodeInt(text, low, high) {
  if (!/^\d{1,6}$/.test(text)) throw new LexError("BAD_ARG");
  const value = parseInt(text, 10);
  if (value < low || value > high) throw new LexError("BAD_ARG");
  return value;
}
function decodeInterests(text) {
  const raw = text.split(",");
  if (raw.length < 1 || raw.length > 8) throw new LexError("BAD_ARG");
  const values = [];
  for (const item of raw) {
    const value = decodeWord(item);
    if (values.includes(value)) throw new LexError("BAD_ARG");
    values.push(value);
  }
  return values;
}
function requireArity(args, count) {
  if (args.length !== count) throw new LexError("BAD_ARG");
  return args;
}
module.exports = { LexError, tokenize, decodeWord, decodeId, decodeInt, decodeInterests, requireArity };
