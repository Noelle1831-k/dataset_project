# QuickSearch CLI Specification

QuickSearch is a deterministic stdin/stdout reference-book index. Each non-empty
line is one command. Commands and arguments are separated by whitespace; text
arguments containing spaces use double quotes. A backslash escapes the next
character inside quotes. Blank lines are ignored. `EOF` or `QUIT` terminates
with exit status 0. Every accepted command emits one or more uppercase result
lines. Invalid commands emit exactly one `ERR <CODE>` line and never abort.

## Book fields
A book has a positive integer id (1..999999), publication year (0..2100),
integer score (0..10000), and title, author, summary text. Text is trimmed;
title length is 1..80, author 1..60, summary 1..200. At most 512 books exist.
Search is ASCII case-insensitive substring matching. Occurrence counts are
non-overlapping. Relevance is `5 * title_hits + 3 * author_hits + 2 *
summary_hits`. Search ordering is relevance descending, score descending, id
ascending. List ordering is year ascending, then id ascending.

## Commands
- `ADD id year score "title" "author" "summary"` -> `OK ADD id`
- `UPDATE id year score "title" "author" "summary"` -> `OK UPDATE id`
- `DEL id` -> `OK DEL id`
- `SEARCH "term"` -> zero or more `RESULT id relevance score title`, or `NONE`
- `LIST` or `LIST lo hi` -> zero or more `LIST id year score title`, or `NONE`
- `READ id` -> `OK READ id`
- `DROP id` -> `OK DROP id`
- `UNDO [n]` -> `OK UNDO done`; n defaults to 1 and is 1..100
- `STATS` -> `STATS books=N reading=R total_score=S mean_score=M median_score=D top_author=A`

Successful mutations are recorded for undo. Undoing DEL restores the book and
its reading-list membership; undoing UPDATE restores the old record. Duplicate
ids, missing ids, duplicate reads, absent reading-list entries and an empty
undo stack are errors. If a requested undo count exceeds the stack depth, all
available actions are undone and the actual count is reported.
`STATS` uses floor mean and lower median. The top author is the author with the
most books; ties use greater total score, then ASCII lexicographic author order.
