Got it! You want to follow the exact formulas used in your two C programs.

- Dijkstra: Use the `d(u) + c(u,v) < d(v)` formula.
- Bellman–Ford (your uploaded program's approach): Use the `c[i,k] + c[k,j] < c[i,j]` formula.

Let's solve the same graph using both methods.

# 1. Dijkstra's Algorithm

Formula:

\\[ d(u)+c(u,v)\<d(v) \\]

If TRUE:

\\[ d(v)=d(u)+c(u,v) \\]

Source = A

Initial distance:

| A | B | C | D | E |
| - | - | - | - | - |
| 0 | ∞ | ∞ | ∞ | ∞ |

### Step 1: Select A

A → B:

\\[ 0+4<\infty \\]

\\[ d(B)=0+4=4 \\]

A → C:

\\[ 0+2<\infty \\]

\\[ d(C)=0+2=2 \\]

Updated: `0, 4, 2, ∞, ∞`

### Step 2: Select C (minimum = 2)

C → B:

\\[ 2+1<4 \\]

\\[ d(B)=2+1=3 \\]

C → D:

\\[ 2+8<\infty \\]

\\[ d(D)=2+8=10 \\]

C → E:

\\[ 2+10<\infty \\]

\\[ d(E)=2+10=12 \\]

Updated: `0, 3, 2, 10, 12`

### Step 3: Select B (minimum = 3)

B → D:

\\[ 3+5<10 \\]

\\[ d(D)=3+5=8 \\]

Updated: `0, 3, 2, 8, 12`

### Step 4: Select D (minimum = 8)

D → E:

\\[ 8+2<12 \\]

\\[ d(E)=8+2=10 \\]

Updated: `0, 3, 2, 8, 10`

### Step 5: Select E

All vertices visited. Stop.

Final result:

| Destination | A | B | C | D | E  |
| ----------- | - | - | - | - | -- |
| Cost        | 0 | 3 | 2 | 8 | 10 |

# 2. Bellman–Ford (your uploaded matrix-based method)

Your uploaded `findDVR()` program uses the following formula. Technically, this is the Floyd–Warshall algorithm.

Formula:

\\[ \boxed{c[i,k]+c[k,j]\<c[i,j]} \\]

If TRUE:

\\[ \boxed{c[i,j]=c[i,k]+c[k,j]} \\]

Notice: The assignment must use the sum of both costs, not just `c[i,j] + c[k,j]`.

We use the same graph.

### Initial cost matrix

| From/To | A | B | C  | D | E  |
| ------- | - | - | -- | - | -- |
| A       | 0 | 4 | 2  | ∞ | ∞  |
| B       | 4 | 0 | 1  | 5 | ∞  |
| C       | 2 | 1 | 0  | 8 | 10 |
| D       | ∞ | 5 | 8  | 0 | 2  |
| E       | ∞ | ∞ | 10 | 2 | 0  |

Here, `k` is the intermediate vertex.

### Iteration 1: k = A

Check whether travelling through A gives a shorter path.

Example: B → A → C

\\[ c[B,A]+c[A,C]\<c[B,C] \\]

\\[ 4+2<1 \\]

\\[ 6<1 \quad \times \\]

No update.

After checking all pairs through A, the matrix remains unchanged.

### Iteration 2: k = B

Example: A → B → D

\\[ c[A,B]+c[B,D]\<c[A,D] \\]

\\[ 4+5<\infty \\]

\\[ 9<\infty \quad \checkmark \\]

Update:

\\[ c[A,D]=4+5=9 \\]

Another example: C → B → D

\\[ 1+5<8 \\]

\\[ 6<8 \quad \checkmark \\]

\\[ c[C,D]=1+5=6 \\]

Updated matrix:

| From/To | A | B | C  | D | E  |
| ------- | - | - | -- | - | -- |
| A       | 0 | 4 | 2  | 9 | ∞  |
| B       | 4 | 0 | 1  | 5 | ∞  |
| C       | 2 | 1 | 0  | 6 | 10 |
| D       | 9 | 5 | 6  | 0 | 2  |
| E       | ∞ | ∞ | 10 | 2 | 0  |

### Iteration 3: k = C

Example: A → C → B

\\[ c[A,C]+c[C,B]\<c[A,B] \\]

\\[ 2+1<4 \\]

\\[ 3<4 \quad \checkmark \\]

\\[ c[A,B]=2+1=3 \\]

Example: A → C → D

\\[ 2+6<9 \\]

\\[ 8<9 \quad \checkmark \\]

\\[ c[A,D]=2+6=8 \\]

Example: A → C → E

\\[ 2+10<\infty \\]

\\[ 12<\infty \quad \checkmark \\]

\\[ c[A,E]=2+10=12 \\]

Updated matrix:

| From/To | A  | B  | C  | D | E  |
| ------- | -- | -- | -- | - | -- |
| A       | 0  | 3  | 2  | 8 | 12 |
| B       | 3  | 0  | 1  | 5 | 11 |
| C       | 2  | 1  | 0  | 6 | 10 |
| D       | 8  | 5  | 6  | 0 | 2  |
| E       | 12 | 11 | 10 | 2 | 0  |

### Iteration 4: k = D

Example: A → D → E

\\[ 8+2<12 \\]

\\[ 10<12 \quad \checkmark \\]

\\[ c[A,E]=8+2=10 \\]

Example: B → D → E

\\[ 5+2<11 \\]

\\[ 7<11 \quad \checkmark \\]

\\[ c[B,E]=5+2=7 \\]

Example: C → D → E

\\[ 6+2<10 \\]

\\[ 8<10 \quad \checkmark \\]

\\[ c[C,E]=6+2=8 \\]

Updated matrix:

| From/To | A  | B | C | D | E  |
| ------- | -- | - | - | - | -- |
| A       | 0  | 3 | 2 | 8 | 10 |
| B       | 3  | 0 | 1 | 5 | 7  |
| C       | 2  | 1 | 0 | 6 | 8  |
| D       | 8  | 5 | 6 | 0 | 2  |
| E       | 10 | 7 | 8 | 2 | 0  |

### Iteration 5: k = E

Check all pairs through E.

No shorter paths are found. Therefore, stop.

Final cost matrix

| From/To | A  | B | C | D | E  |
| ------- | -- | - | - | - | -- |
| A       | 0  | 3 | 2 | 8 | 10 |
| B       | 3  | 0 | 1 | 5 | 7  |
| C       | 2  | 1 | 0 | 6 | 8  |
| D       | 8  | 5 | 6 | 0 | 2  |
| E       | 10 | 7 | 8 | 2 | 0  |

# 3. Important difference for your lab exam

| Dijkstra                               | Matrix-based algorithm                          |
| -------------------------------------- | ----------------------------------------------- |
| Uses `d(u) + c(u,v) < d(v)`            | Uses `c[i,k] + c[k,j] < c[i,j]`                 |
| Selects minimum unvisited vertex       | Selects intermediate vertex k                   |
| Updates one-dimensional distance array | Updates two-dimensional cost matrix             |
| Link State                             | Your uploaded code's repeated matrix relaxation |

One important correction: Your second uploaded program is Floyd–Warshall, not standard Bellman–Ford. Follow the matrix formula above when explaining that particular program.