# Lyrics Analyzer — Model-B contract

Pure stdin -> stdout line protocol. Blank lines ignored. `EXIT`, `QUIT` or EOF ends
the loop with status 0. Every invalid input prints one `ERR <CODE>` line and the
process keeps running.

## Tokenizing
`COMMAND rest`. Commands are upper-cased. `key=value` pairs are whitespace
separated and keys are lower-cased; later duplicates win. A malformed pair / empty
value yields `ERR MISSING_ARG` (no `=` at all yields `ERR BAD_ARG`). Integers are
decoded manually: optional `-` then digits only, magnitude <= 100000000.

Words: maximal runs of ASCII letters, lower-cased. Punctuation is a separator.
Letters = sum of token lengths.

## Commands
1. `REGISTER id=<id> title=<t> genre=<g> bpm=<n>`
   - id: 1..16 chars, alnum/_/-; title: 1..40 chars, alnum/_/-; genre in GENRES.
   - bpm: 20..300 inclusive.
   - Errors: `ERR BAD_ID`, `ERR BAD_TITLE`, `ERR BAD_GENRE`, `ERR BAD_BPM`,
     `ERR DUP_ID`, `ERR MISSING_ARG`.
   - Output: `OK REGISTERED <id>`
2. `LINE id=<id> text=<free text to end of line>`
   - `text=` takes the whole remainder (may contain spaces). Empty text is
     `ERR BAD_TEXT`; unknown id is `ERR NOT_FOUND`.
   - Output: `OK LINE <id> lines=<n> words=<n>`
3. `UPDATE id=<id> field=<title|genre|bpm|status> value=<v>`
   - Validates with the same rules as REGISTER; status accepts ACTIVE/ARCHIVED in
     any letter case and is normalised to upper case. Genre is lower-cased.
   - Output: `OK UPDATED <id> <field>=<v>` (the normalised value).
   - Errors: `ERR NOT_FOUND`, `ERR BAD_FIELD`, plus the field validators.
4. `REMOVE id=<id>` -> `OK REMOVED <id>`; `ERR NOT_FOUND`.
5. `REPORT id=<id>` -> one line:
   `REPORT <id> lines=.. words=.. unique=.. avg_len_bp=.. lexical_bp=.. sentiment_bp=..
   rhyme_bp=.. repetition_bp=.. theme=.. status=.. bpm=.. genre=..`
   - Not found: `ERR NOT_FOUND`.
6. `LEADERBOARD metric=<m> top=<k> [genre=<g>] [status=<s>] [min_bpm=<n>]`
   - metric in words, unique, avg_len, lexical, sentiment, rhyme, repetition, lines.
   - top 1..50, filters are optional and conjunctive, min_bpm inclusive.
   - Order: value DESC, then id ASC. Output:
     ```
     LEADERBOARD metric=<m> count=<n>
     RANK <r> id=<id> value=<v>
     ```
   - `count` is the number of emitted rows (min(k, filtered size)).
7. `ROLLBACK steps=<n>` (n >= 0)
   - The journal stores a snapshot of the whole registry before each successful
     mutation. It keeps at most 64 snapshots, discarding the oldest first.
     `ROLLBACK n` undoes the last n mutations.
   - n beyond available snapshots -> `ERR ROLLBACK_RANGE`, state untouched.
   - Output: `OK ROLLBACK steps=<n> songs=<remaining song count> journal=<remaining snapshots>`

## Metrics (integer only)
- unique = number of distinct word tokens; avg_len_bp = letters*10000/words;
  lexical_bp = unique*10000/words; repetition_bp = maxfreq*10000/words.
- sentiment_bp = sign(pos-neg) * (|pos-neg|*10000/words); pos/neg come from the
  fixed lexicon, counted per occurrence.
- rhyme_bp = rhyme_hits*10000/(lines-1), 0 when lines < 2. A rhyme hit is two
  consecutive lines whose final tokens share their last two characters.
- All divisions are floor divisions on non-negative magnitudes, or sign applied
  after dividing an absolute value. Empty songs report 0 for every metric.
- theme: LOVE if the most frequent word is in the love lexicon, else NIGHT if the
  top word is in the night lexicon, else ANTHEM if in the anthem lexicon, else
  GENERAL; ties on frequency resolve to the lexicographically smallest word.
- sent_bp is in [-10000, 10000].

## Vocabulary
GENRES = pop rock rap folk jazz electronic classical metal
POSITIVE = love joy light smile dream bright warm free hope sun gold shine
NEGATIVE = pain cry cold dark lost fear hate break alone rain shadow
LOVE = love heart baby kiss stay
NIGHT = night dark shadow cold moon
ANTHEM = fire burn rise fight loud
Statuses: ACTIVE, ARCHIVED.
