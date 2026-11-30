# CIS-277 Assignment 5: Campus Graph Search with BFS and DFS

## Student

Sean Park

## Design

Initial plan. Each walkway is stored in both directions. Every building gets a row. Neighbors are sorted, and each neighbor is stored once.

BFS uses a FIFO queue. A vertex is marked when it is enqueued, and its parent is saved then. The route is rebuilt from those parents. DFS records a building on entry. When a branch ends, that call returns to the caller.

The queue, mark-on-enqueue, and parent rebuild come from `shortestRoute` in `campus_bfs.cpp`. That file hard-coded A–H. `buildGraph` takes an edge list. DFS is new.

```text
    A
   / \
  B   C
  |   |
  D—— E
      |
      F
```

Hand predictions, separate from the results below. After A the queue is [B, C]. After B it is [C, D]. After C it is [D, E]. BFS from A to F is A C E F. DFS is A, B, D, E, C, F. C returns first. E resumes and visits F.

## How to Compile

```bash
g++ -std=c++23 -Wall -Wextra -pedantic main.cpp GraphSearch.cpp -o campus_search
g++ -std=c++23 -Wall -Wextra -pedantic -I. tests/student_tests.cpp GraphSearch.cpp -o student_tests
```

## How to Run

```bash
./campus_search
./student_tests
python3 validate.py
```

In Windows PowerShell, run `.\campus_search.exe` and `.\student_tests.exe` after building.

## Tests and Results

The campus walkways, C–E closed, E–F closed, A to A, duplicate edges, the empty graph, and B–D removed all matched. `python3 validate.py` passed.

| Case | Expected | Actual |
| --- | --- | --- |
| Original, A to F | BFS A C E F; DFS A, B, D, E, C, F | pass |
| C–E closed, A to F | BFS A B D E F; DFS A, B, D, E, F, C | pass |
| E–F closed, A to F | BFS empty; DFS A, B, D, E, C | pass |
| A to A | BFS A; DFS A, B, D, E, C, F | pass |
| B–D removed, A to D | BFS A C E D; DFS A, B, C, E, D, F | pass |

## Analysis Questions

1. Why does C remain ahead of D after BFS processes B? How does this affect the parent of E?

    A enqueues B, then C. B puts D behind C. C is processed first, so E's parent is C.

2. What does the DFS call for C do when it finds both neighbors marked? Which call resumes on the original map?

    A and E are already marked, so C returns. E resumes and visits F.

3. Give the time and auxiliary space bounds for BFS and DFS.

    Both are O(V + E) time. BFS uses O(V) for visited flags, parents, the queue, and the route. DFS uses O(V) for visited flags, the stack, and the order. The returned vector is separate from the queue or stack.

## AI Use

Cursor was used to help write the graph functions, the demonstration, and the student tests. The BFS steps were adapted from `campus_bfs.cpp`. I checked the result by compiling, running `./campus_search`, running `./student_tests`, and running `python3 validate.py`.
