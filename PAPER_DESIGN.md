# Paper design (copy by hand)

## Data structure choice
Doubly linked list: one node = one line (text, prev, next).
Why: inserting or deleting in the middle only changes links, no shifting.
Drawing: head -> [L1] <-> [L2] <-> [L3] <- tail

## Insert line so it becomes line n
1. If n < 1 or n > count+1, stop.
2. Make a new node with the text.
3. after = node now at line n (NULL if at end).
4. new.next = after; new.prev = after.prev (or tail).
5. Point the previous node (or head) to new.
6. Point after (or tail) back to new.
7. count = count + 1

## Delete line n
1. p = node at line n; if none, stop.
2. p.prev.next = p.next (or head = p.next).
3. p.next.prev = p.prev (or tail = p.prev).
4. Free p; count = count - 1

## Find word
For each node from head: if text contains word, print line number and text.
