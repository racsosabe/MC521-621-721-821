# Problem A - Multiple Substring Search

To solve this problem, we will use the so-called _super links_, which point to the longest suffix of node $u$ that is a terminal node (or to the root if none exists). While processing the text, we can mark the visited nodes and iterate over their super links up to the root to determine which patterns occur in the text. To avoid marking the same pattern multiple times, we can "clean" the super links after using them, that is, assign them to the root after marking the used patterns.

The complexity will be $O\left(|t| + \sum\limits_{i = 1}^{n}|s_{i}|\cdot |\Sigma|\right)$.

# Problem B - Multiple Substring Search 2

To solve this problem, we must notice that if a node $u$ is visited once, then the entire path of suffix links up to the root is also visited. This gives us the idea that we can process the text $t$ and add $1$ to the occurrence count of each visited state in each of its prefixes. Then, we can propagate the occurrences from each node $u$ to its suffix link $suf[u]$. To do this, we can use the same BFS that builds the automaton to obtain the nodes ordered by level. Notice that we can compute the answer of a string $s_{i}$ just using the corresponding node in the automaton (this can be stored in an array to avoid processing the string again).

The complexity will be $O\left(|t| + \sum\limits_{i = 1}^{n}|s_{i}|\cdot |\Sigma|\right)$.

# Problem C - Multiple Substring Search 3

We can apply the same criterion as in the **Multiple Substring Search 2** problem, but this time we will propagate the leftmost and rightmost occurrences of each node.

The complexity will be $O\left(|t| + \sum\limits_{i = 1}^{n}|s_{i}|\cdot |\Sigma|\right)$.

# Problem D - Sub-trie-val

To solve this problem, we can use the same idea as in the **Multiple Substring Search 2** problem to mark the frequency of each node while performing a DFS over the trie.

The complexity will be $O\left(n + \sum\limits_{i = 1}^{m}|s_{i}|\cdot |\Sigma|\right)$.

# Problem E - Contain Me


To solve this problem, we can define an attribute $banned[u]$ for each node $u$, which will be set to true if it contains any string from our set as a suffix. It is clear that if we want to count the number of strings that **do not** contain any of the patterns, we can simply count the number of paths from the root node to any other node that has not passed through any node with $banned[u] = \texttt{true}$.

With this in mind, we can compute the answer by complement. First, we define the adjacency matrix $M$ of the automaton under the restriction that we cannot traverse banned nodes, and then compute $M^{L}$ in $O((\sum\limits_{i = 1}^{n}|s_{i}|)^{3}\log{L})$, which runs in time. Finally, we subtract the values $M^{L}_{0, i}$ for all nodes $i$ from $26^{L}$ modulo $239$.

The final complexity will be $O\left(\left(\sum\limits_{i = 1}^{n}|s_{i}|\right)^{3}\log{L} + \sum\limits_{i = 1}^{n}|s_{i}|\cdot|\Sigma|\right)$.

# Problem F - Contain Us All


To solve this problem, we observe that since we are asked for the shortest possible string, we can think in terms of a BFS. Now, since the number of strings is small, we can use a bitmask to represent all the strings contained in each node by propagating the mask from $suf[u] \to u$. Then, since BFS will ensure the minimal required length, we can define a graph whose vertices are of the form $(state, mask)$, where $state$ is the automaton state and $mask$ is the bitmask representing the strings contained in the string constructed along the corresponding path.

The complexity will be $O\left(\sum\limits_{i = 1}^{n}|s_{i}| \cdot 2^{n} \cdot |\Sigma|\right)$.

# Problem G - Wireless Password

To solve this problem, we can use an idea similar to the one from the **Contain Us All** problem and use bitmasks to represent the strings contained in the nodes of the automaton. This time, we will use dynamic programming to count the number of strings that satisfy the given condition.

The complexity will be $O\left(n \cdot \sum\limits_{i = 1}^{m}|s_{i}| \cdot 2^{m} \cdot |\Sigma|\right)$ per test case.

# Problem H - Binary Viruses


To solve this problem, we can use the idea from the **Contain Me** problem, banning certain nodes that contain any string from our set of patterns. Note that if there exists a cycle in the graph obtained by removing the nodes $u$ with $banned[u] = \texttt{true}$ from the automaton, then following that cycle indefinitely will naturally form a string that does not contain any of the patterns, so the answer will be `YES`. Otherwise, the answer will be `NO`.

The complexity will be $O\left(\sum\limits_{i = 1}^{n}|s_{i}| \cdot |\Sigma|\right)$.

# Problem I - Name the baby

To solve this problem, we can define a function $DP(pos, state, valid)$ that counts the number of valid strings given that the first $pos$ characters have already been assigned, the automaton is currently at state $state$, and $valid$ indicates whether a pattern from the set has already been matched or not. Naturally, since the final count can be very large, we will minimize that value with $k$ or some value greater than or equal to the maximum possible $k$ ($10^{18}$).

Using this counting function, we can apply the standard algorithm that finds the $k$-th element in a decision tree to determine which character should be placed next in the answer.

The complexity will be $O\left(l \cdot  |\Sigma| \cdot \left(1 + \sum\limits_{i = 1}^{n}|s_{i}|\right)\right)$.

# Problem J - Reciting Words

To solve this problem, we could apply an idea identical to that of the **Contain Me** problem, but with a modification to the fast matrix exponentiation so that it computes not only $M^{L}$ but also $M + M^{2} + \cdots + M^{L}$. This would have the same asymptotic complexity as that problem, but with a somewhat heavy constant factor.

We will instead design a solution that directly computes the answer—that is, the number of strings that _do_ contain at least one pattern. Consider the following observation:

**Observation:** We can classify all valid strings by the first position at which they become valid, that is, the first position containing some pattern. This allows us to mark those nodes as _absorbing_ in the automaton.

Using this observation, we will define all states that contain some pattern as a suffix as _special_, while the others will be called _normal_. Now, note that special nodes must have $|\Sigma|$ transitions to themselves (the absorbing property), and normal states behave as usual. However, with this adjacency matrix structure, we would still need to compute the sum $M + M^{2} + \cdots + M^{L}$, which is exactly what we want to avoid. Therefore, we add an extra _terminal_ state, which has a single self-transition representing that the string in question stops growing—remaining valid with a length less than $L$.

Finally, we sum the number of length-$L$ paths from the root node to all special nodes and to the terminal node.

The complexity will be $O\left(\left(\sum\limits_{i = 1}^{n}|s_{i}|\right)^{3}\log{L} + \sum\limits_{i = 1}^{n}|s_{i}|\cdot|\Sigma|\right)$ per test case.

# Problem K - Censored!


To solve this problem, we can use the idea from the **Contain Me** problem involving banning nodes and apply DP to compute the number of strings that do not contain any of the patterns. The only implementation detail is that the problem will require using a `BigInteger` class, since the answer might not fit into an `unsigned long long`.

The complexity will be $O\left(m^{2} \log{n} \cdot \sum\limits_{i = 1}^{n}|s_{i}| \cdot |\Sigma|\right)$, where the $O(m\log{n})$ factor comes from using `BigInteger` for addition operations.

# Problem L - Ring


To solve this problem, we can apply the classic DP approach to build strings in increasing order of length. However, since we are asked to minimize the strings lexicographically among the valid answers, we will compress them. We can construct a string at level $(l + 1)$ from the pair $(\text{mapping at level } l, \text{added character})$. Naturally, we will choose the smallest possible pair for each state at level $(l + 1)$. After assigning all pairs, we can sort them lexicographically and assign the new mappings for the level, adding a logarithmic factor for a simple implementation or keeping the same complexity using Radix Sort.

The complexity will be $O\left(l \cdot \sum\limits_{i = 1}^{n}|s_{i}|\left(|\Sigma| + \log{\left(\sum\limits_{i = 1}^{n}|s_{i}|\right)}\right)\right)$.

# Problem M - DNA Repair

To solve this problem, we can use the idea of banning nodes to determine which nodes should not be visited in the DP that minimizes the number of changes required for the string to avoid containing any of the patterns.

The complexity will be $O\left(|p| \cdot \sum\limits_{i = 1}^{n}|s_{i}| \cdot |\Sigma|\right)$.

# Problem N - Dynamic Aho Corasick

To solve this problem, we will consider having automata that contain $2^{k}$ strings for $k \geq 0$, ensuring that the $k$ values used are **different**. Note that if we can maintain this structure, then $k = O(\log{q})$ at all times.

The structure will consider the sequence of strings (which will be added **at the end** thanks to the queries) $s_{1}, s_{2}, \ldots, s_{n}$, which will be grouped following the powers in the binary representation of $n$ **from left to right**. That is, for $n = 7$, the strings will be grouped as follows:

$$ {s_{1}, s_{2}, s_{3}, s_{4}}, {s_{5}, s_{6}}, {s_{7}} $$

For the insertion of a new string, note that this will add a group of size $1$, so we have a few possibilities:

-   If a group of size $1$ already exists, we will need to merge them into a group of size 2, then check if there is any group of size 2 to merge again if necessary, and continue until all groups have different sizes.
    
-   If no previous group of size $1$ exists, the groups remain as they are.
    

Notice that the first case is equivalent to merging all groups of sizes $2^{x}$ with $0 \le x < LSO(n)$ with the new string, where $LSO(a)$ is the position of the least significant set bit of $a$. For example, to insert string $s_{8}$, we would have a single group of size 8:

$$ {s_{1}, s_{2}, s_{3}, s_{4}, s_{5}, s_{6}, s_{7}, s_{8}} $$

Since each string either stays in the same group (does nothing) or moves to a group at least twice the size of its original group, the cumulative complexity will be $O\left(\log{q} \cdot \sum\limits_{i = 1}^{q}|s_{i}| \cdot |\Sigma|\right)$. The provided implementation maintains a memory usage of $O\left(\sum\limits_{i = 1}^{q}|s_{i}|\right)$, so the time constant is light.

# Problem O - Purify

To solve this problem, we will enhance the information stored in each node so that now $u$ stores the length of its shortest suffix that is a pattern from our set (or 0 if none exists). With this information, we can use a stack that stores the visited positions and their corresponding states, removing elements as needed.

The complexity is $O\left(|p| + \sum\limits_{i = 1}^{n}|s_{i}|\cdot|\Sigma|\right)$.

# Problem P - Frequency of String

To solve this problem, we can observe that all strings $m_{i}$ are different, so each node will be associated with at most a single pattern. This allows us to maintain a complexity of $O\left(|s| \cdot \sqrt{\sum\limits_{i = 1}^{n}|m_{i}|}\right)$ by using super links to generate all occurrences of each string $m_{i}$.

After computing the occurrences for each string, it is enough to minimize the string that contains at least $k_{i}$ occurrences of $m_{i}$, which will naturally have consecutive occurrences. These can thus be computed in $O(occ(s, m_{i}))$, where $occ(s, t)$ is the number of occurrences of $t$ in $s$.

The final complexity will be $O\left(|s| \cdot \sqrt{\sum\limits_{i = 1}^{n}|m_{i}|} + \sum\limits_{i = 1}^{n}|m_{i}|\cdot|\Sigma|\right)$.

# Problem Q - Exciting Menus

To solve this problem, we should try to break down each term of the product we want to maximize to understand how we could compute the optimal answer:

-   $popularity(S^{i}_{j, k})$: The number of strings in the set that contain the substring $S_{i}[j, k]$ as a prefix. This means that **we will only work with prefixes of the strings $S_{i}$**.
    
-   $A^{i}_{k}$: Value associated with the prefix of length $k$ of string $S_{i}$.
    
-   $|S^{i}_{j, k}|$: Length of the substring under consideration.
    

Notice that for a prefix $X$, we can choose in which string it will occur, that is, in which node $u$ such that $X$ is a suffix of its path. We do this to optimize the $A$ used, since the other two quantities are fixed for $X$. Initially, we assume that when inserting a string into the automaton, we will maximize the $A$ associated with each node.

Then, we can use a DFS to calculate $popularity$ and also propagate the maximum possible $A$ for each node $u$, receiving information from nodes $v$ such that $suf[v] = u$.

Finally, we can compute the answer associated with each node in linear time.

The final complexity will be $O\left(\sum\limits_{i = 1}^{N}|S_{i}|\cdot|\Sigma|\right)$ per test case.

# Problem R - Death DBMS

To solve this problem, we can take advantage of the super links to perform $O\left(\sum\limits_{i = 1}^{k}|q_{i}| \cdot \sqrt{\sum\limits_{i = 1}^{n}|s_{i}|}\right)$ iterations in total if we propagate information to the patterns. It is straightforward to see that we can maintain a multiset at each node to store all the values associated with it, since the names are not necessarily distinct.

Since updating the value for one of the suspects would take $O(\log{n})$, the final complexity will be  
$O\left(q\log{n} + \sum\limits_{i = 1}^{k}|q_{i}| \cdot \sqrt{\sum\limits_{i = 1}^{n}|s_{i}|} + \sum\limits_{i = 1}^{n}|s_{i}|\cdot |\Sigma|\right)$.

# Problem S - Legen...

To solve this problem, we will view the automaton as a graph and assign weights to its edges. These weights will be the sum of the values associated with each pattern that is a suffix of the node under consideration.

Once this model is established, the problem reduces to finding the path of length $l$ with the maximum possible weight. To achieve this, we can use a variation of matrix multiplication on the weight matrix and compute the answer in  
$O\left(\left(\sum\limits_{i = 1}^{n}|s_{i}|\right)^{3}\log{l} + \sum\limits_{i = 1}^{n}|s_{i}|\cdot|\Sigma|\right)$.

# Problem T - Tachibana Kanade's Tofu

To solve this problem, we must construct the automaton with each node $u$ storing the sum of the weights of all its suffixes that are patterns. This will serve as a supporting tool to compute a digit DP that keeps track of the position, remaining capacity (knapsack-style), whether the number being constructed is less than the limit, and whether the number has started (leading zeros are not counted).

The final complexity will be  
$O((|l| + |r|) \cdot \sum\limits_{i = 1}^{n}|s_{i}| \cdot k + \sum\limits_{i = 1}^{n}|s_{i}|\cdot|\Sigma|)$.

# Problem U - e-Government

To solve this problem, we will use the tree structure formed by the suffix links to efficiently propagate information from a node $u$ to all nodes $v$ that contain it as a suffix. Note that if we use DFS timestamps and a Fenwick Tree, we can add values to a contiguous range of positions and query the accumulated value of a specific position in $O\left(\log{\left(\sum\limits_{i = 1}^{n}|s_{i}|\right)}\right)$.

By maintaining this propagation structure, we can answer a query in $O\left(|text| \cdot \log{\left(\sum\limits_{i = 1}^{n}|s_{i}|\right)}\right)$.

The final complexity will be  
$O\left((q + T)\cdot \log{\left(\sum\limits_{i = 1}^{n}|s_{i}|\right)} + \sum\limits_{i = 1}^{n}|s_{i}| \cdot |\Sigma|\right)$,  
where $T$ is the sum of the lengths of all queried texts.

# Problem V - You Are Given Some Strings...

To solve this problem, we can compute the number of patterns that end at each position $i$ ($prefix[i]$), as well as the number of patterns that start at each position $i$ ($suffix[i]$). For the first subproblem, we can use the automaton, where each node stores the number of suffixes that are patterns (which can be calculated during the BFS construction), and iterate over each prefix of $t$.

Noting that the second subproblem is exactly the same as the first one but using the reversed patterns and the reversed $t$, we can reuse the same function to compute both vectors in $O(|t|)$.

Finally, we compute the product of all valid $prefix[i] \times suffix[i + 1]$ values in $O(|t|)$.

The final complexity will be $O(|t| + \sum\limits_{i = 1}^{n}|s_{i}| \cdot |\Sigma|)$.

# Problem W - Duff is Mad

To solve this problem, we must note that we should group the queries by $k$, since each string should be scanned **only once** to avoid a TLE. Now, to compute range queries for each $k$, we can reformulate them as “subtract all occurrences with position $< l$” and “add all occurrences with position $\leq r$.”

We can iterate over each string $s_k$ and store every visited node (along with its frequency) to answer the queries in $O\left(\sqrt{\sum\limits_{i = 1}^{n}|s_{i}|}\cdot\log{n}\right)$ for each position $l$ and $r$.

Since we can use the `upper_bound` function for searching, the constant factor in the query time remains small.

The final complexity will be $O\left(\sum\limits_{i = 1}^{n}|s_{i}|\cdot \left(|\Sigma| + \sqrt{\sum\limits_{i = 1}^{n}|s_{i}|}\cdot\log{n}\right)\right)$.