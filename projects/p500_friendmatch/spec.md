# FriendMatch CLI Contract

Profiles: ADD id name age city interests. Interest lists are comma-separated lowercase tags (1..6 unique).
Matching score = 50*shared interests + 20 same city + max(0, 20-age gap).
Commands: ADD, UPDATE (name|age|city|interests), DELETE, MATCH id k, SEARCH csv min max, UNDO, STATS, QUIT.
All successful replies start with OK or a fixed report line. Invalid input replies ERR CODE and never exits non-zero.
