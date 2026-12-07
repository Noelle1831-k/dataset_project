# NotePalette CLI

stdin -> stdout line protocol. Blank lines ignored. `QUIT` or EOF exits 0.
Every rejected request prints one `ERR <CODE>` line and keeps the process alive.

## Commands

    PALETTE <pid> <name> <category>   -> OK PALETTE <pid>
    ADD     <pid> <#RRGGBB> <note>    -> OK ADD <pid> <index>
    DEL     <pid> <index>             -> OK DEL <pid> <index>
    MOVE    <pid> <from> <to>         -> OK MOVE <pid> <to>
    DUP     <pid> <index>             -> OK DUP <pid> <newindex>
    UNDO    [n]                       -> OK UNDO <actually_undo_count>
    SHOW    <pid> | SHOW ALL           -> P line + C lines | L lines | NONE
    RANK    <k>                       -> R lines | NONE
    STATS   <pid> | STATS ALL          -> S line | SA line

`pid` is 1..999999. `index` is 0-based. `category` in warm/cool/pastel/neutral.
`note` is a single token of 1..24 chars (`-` means empty note). Name token 1..20 chars,
alphanumeric plus `_` and `-`. Hex is normalized to uppercase `#RRGGBB`.

## Output shapes

    P <pid> <name> <category> <count>
    C <index> <hex> <note|-> <lum> <hue|-1>
    L <pid> <category> <count> <avgLum>
    R <rank> <pid> <score> <count>
    S <pid> <count> <avgLum> <minLum> <maxLum> <distinctHueBuckets> <contrast100>
    SA <paletteCount> <colorCount> <avgLum> <distinctHueBuckets>

## Integer color math (parity critical)

    lum   = (r*299 + g*587 + b*114) / 1000            (floor, non-negative)
    hue   = HSL hue degrees 0..359, truncating integer division, -1 if achromatic
    bucket= hue / 30                                   (12 buckets, bitmask)
    score = buckets*1000 + (sumLum/count)*2 + (maxLum-minLum)
    contrast100 = (maxLum+13)*100 / (minLum+13)

## Error codes

ERR CMD (unknown), ERR ARGS (arity/type), ERR EXISTS, ERR NOENT, ERR RANGE,
ERR HEX, ERR CAT, ERR NOTE, ERR UNDO.
## Determinism

No clock, no RNG, no file or network I/O. Ranking ties: score desc, count desc, pid asc.
