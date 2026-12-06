# Language Learning Tracker

Line protocol engine. Blank lines are ignored; EOF or QUIT exits 0. Invalid input prints `ERR <CODE>` and keeps running.

Commands:
- `GOAL <gid> <target>` upsert a goal (gid 1..1000000, target 1..100000).
- `SESSION <sid> <gid> <minutes> <day>` add a session (1..1000000, existing goal, 1..1440, 0..10000).
- `WORD <wid> <gid> <term> <mastery>` upsert a vocabulary item (term 1..32 safe chars, mastery 0..100).
- `DROP G|S|W <id>` delete a goal (with cascade), session, or word.
- `UNDO` restore the state before the most recent successful mutation.
- `QUERY <gid> <lo> <hi>` list filtered sessions, then aggregate session and vocabulary statistics.
- `RANK <k>` rank goals by capped progress bps, then studied minutes, then gid.
