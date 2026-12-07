# Code Syntax Formatter — Line Protocol Spec

All engines read stdin line by line, write results to stdout, and exit 0 on EOF,
`QUIT`, or a single blank line stream. Blank input lines are ignored. Every
diagnostic is printed as `ERR <CODE>` and never terminates the stream.

## State

- Style profile: id, indent width (1..8 spaces), max line width (20..200),
  brace style (`knr` or `allman`). At most 32 profiles.
- Buffer: id, style id, language (`py|js|c|cpp`), raw source lines,
  revision counter, undo snapshots. At most 64 buffers, 400 lines each.

## Commands

| Command | Meaning |
|---|---|
| `DEFINE <styleId> <indent> <maxWidth> <knr|allman>` | create style profile |
| `LOAD <bufId> <styleId> <lang>` | create empty buffer bound to a style |
| `APPEND <bufId> <code text>` | append one raw source line (text kept verbatim) |
| `FORMAT <bufId>` | format raw lines, replacing buffer contents |
| `CHECK <bufId>` | lint current lines, report issues |
| `UNDO <bufId> [n]` | roll back `n` mutations (default 1) |
| `LIST <lang|*> <id|lines|chars|issues> <k>` | filtered, ranked listing |
| `STATS` | aggregate statistics over all buffers |

## Formatting pipeline

1. Collapse runs of blank space outside double-quoted strings.
2. Leading `}` characters dedent the current depth (clamped at 0).
3. `allman`: a trailing `{` moves to its own line; `} else {` splits.
   `knr`: a lone `{` merges onto the previous emitted line when it fits.
4. Indent with `depth * indent` spaces; wrap lines longer than `maxWidth`
   at the last space, continuation indent is `depth + 1`.
5. Blank runs collapse to one line; leading/trailing blanks are dropped.

## Lint codes

`BRACE` (brace placement), `INDENT` (leading spaces not a multiple of the
indent width), `LONG` (line exceeds max width), `TABS` (hard tab),
`TRAILING` (trailing whitespace). Issue lines are ordered by line then code.

## Output

```
OK DEFINE <styleId> <indent> <maxWidth> <brace>
OK LOAD <bufId> <styleId> <lang>
OK APPEND <bufId> <lineCount>
OK FORMAT <bufId> <lineCount> <charCount>
CHECK <bufId> <issueCount>
ISSUE <lineNo> <CODE>
OK UNDO <bufId> <rev> <lineCount>
LIST <rowCount>
BUF <bufId> <lang> <styleId> <lines> <chars> <issues>
STATS <buffers> <styles> <lines> <chars> <mean> <median> <max>
```

`LIST` sorting: key `id` ascending lexicographic; `lines`, `chars`, `issues`
descending with ascending buffer id as tie-break.

## Error codes

`UNKNOWN_CMD`, `SYNTAX`, `BAD_ID`, `BAD_LANG`, `BAD_BRACE`, `RANGE`,
`DUP_STYLE`, `NO_STYLE`, `DUP_BUF`, `NO_BUF`, `EMPTY_TEXT`, `LIMIT`,
`BAD_KEY`, `NO_HISTORY`.
