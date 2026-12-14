# Contest Scoreboard
 
C++ console scoreboard that answers range queries for wrong attempts
before AC using a 2D prefix sum algorithm.
 
## Input
    n m                  (teams, problems)
    s                    (number of submissions)
    team problem verdict (s lines, AC or WA)
    q                    (number of queries)
    c1 p1 c2 p2          (q lines)
 
## Example input
    3 4
    7
    1 1 WA
    1 1 AC
    1 2 WA
    2 3 AC
    3 4 WA
    3 4 WA
    3 4 AC
    2
    1 1 3 4
    1 1 1 2
 
The two queries return 3 and 1.
 
## Run
```bash
g++ -std=c++17 main.cpp -o scoreboard
./scoreboard
```
 
## Algorithm
Each solved cell holds its wrong attempts before the first AC.
A 2D prefix sum answers every query in O(1).
 
Time: O(s + n*m + q), memory: O(n*m).
 
## Sample output
![Sample output](output.png)
 