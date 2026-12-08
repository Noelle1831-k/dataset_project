'use strict';

const fs = require('fs');
const { tokenize, normalize } = require('./lexer');
const { createRegistry } = require('./registry');
const { createJournal } = require('./journal');
const { createOperations } = require('./ops');

const EXIT_WORDS = ['EXIT', 'QUIT'];

function processTranscript(rawInput) {
  const repository = createRegistry();
  const journal = createJournal();
  const engine = createOperations(repository, journal);
  const output = [];
  for (const line of rawInput.split(/\r?\n/)) {
    let tokens;
    try {
      tokens = tokenize(line);
    } catch (error) {
      output.push('ERR SYNTAX');
      continue;
    }
    if (tokens.length === 0) continue;
    const command = normalize(tokens[0]);
    if (EXIT_WORDS.includes(command)) break;
    try {
      const result = engine.handle(command, tokens.slice(1));
      output.push(...result.lines);
    } catch (error) {
      output.push('ERR SYNTAX');
    }
  }
  return output.length === 0 ? '' : `${output.join('\n')}\n`;
}

function main() {
  const raw = fs.readFileSync(0, 'utf8');
  process.stdout.write(processTranscript(raw));
}

if (require.main === module) main();

module.exports = { processTranscript, main };
