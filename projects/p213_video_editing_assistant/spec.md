# Video Editing Assistant

Line protocol video-project store. Each successful mutation is undoable. Scores are integer basis points in [0,10000].

## Commands
- `ADD <id> <duration_ms> <quality> <cuts>`: create; duration 1000..86400000, quality 0..100, cuts 0..1000.
- `EDIT <id> <cut_ms> <transition_ms> <boost>`: update trim, transition, and boost; cut 0..duration-1000, transition 0..2000, boost 0..100.
- `DEL <id>`: delete an existing clip.
- `UNDO`: restore the state before the latest successful ADD, EDIT, or DEL.
- `LIST <min_score>`: list score-qualified clips in ascending ID order.
- `RANK <k>`: top min(k,n) clips by score descending, then ID ascending.
- `STATS`: count/edit/score aggregate report.

## Score
`quality*100 + (1000-min(1000,abs(transition-500))) + (1000-min(1000,abs(cuts-duration_ms/1000)*20)) + boost*10`, clamped to 10000; all divisions are non-negative integer floor.

## Errors and exits
`ERR SYNTAX`, `ERR ARG`, `ERR DUPLICATE`, `ERR NOT_FOUND`, `ERR CAPACITY`, `ERR UNDO_EMPTY`. Empty lines ignored; EOF or exact uppercase `QUIT` exits with status 0.
