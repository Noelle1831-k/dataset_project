# VideoSubtitleTranslator CLI spec
One command per line, whitespace tokenized, text tokens joined with single spaces. EOF or QUIT exits 0. Blank lines ignored.
Limits: project id alnum/_/- length 1..16; language lowercase letters length 2..8; duration 1..1e9; text printable ASCII length 1..80; 32 projects, 96 live cues/project, 4 translations/cue, 6 undo snapshots/project.
NEW <pid> <src> <dst> <duration_ms> -> OK NEW <pid>; duplicate ERR EXISTS; src==dst ERR LANG.
CUE <pid> <start> <end> <text...> -> OK CUE <idx> <start> <end>; 0<=start<end<=duration; auto idx from 1.
TR <pid> <idx> <lang> <text...> -> OK TR <idx> <lang> <score>; sets manual translation and score.
DEL <pid> <idx> -> OK DEL <idx>; removed cues are not renumbered.
VIEW <pid> <lang> <from> <to> <k> -> VIEW <matched> <shown>, then ROW <idx> <start> <end> <score> <display-text>. Overlap means start<to and end>from. Rank score desc, then start asc, then idx asc. k in 1..20; display-text is translation or original.
STATS <pid> -> STATS <cues> <translated_dst> <coverage_bp> <mean_ms> <median_ms> <words> <best_idx> <best_score>; lower median, floored mean, integer basis points.
UNDO <pid> -> OK UNDO <remaining>; restores state before latest CUE/TR/DEL.
Errors print ERR <CODE> and continue: SYNTAX, ARG, RANGE, EXISTS, NO_PROJECT, NO_CUE, NO_UNDO, TEXT, LANG, CAPACITY.
Score of text: words*40 + ascii_letters*2 + vowels*3 - digits*8, floored at 0; untranslated cue = 0. Vowels are a,e,i,o,u case-insensitive.
