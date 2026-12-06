#include <stdlib.h>
#include <string.h>

#define MAXV 200005
#define HASH_SIZE 524288

int keys[HASH_SIZE];
int ids[HASH_SIZE];

int head[MAXV], to[MAXV], nextEdge[MAXV];
int indegree[MAXV], outdegree[MAXV];
int stack[MAXV], path[MAXV];
int values[MAXV];

unsigned int hashValue(int x) {
    unsigned int h = (unsigned int)x;
    h ^= h >> 16;
    h *= 0x7feb352d;
    h ^= h >> 15;
    h *= 0x846ca68b;
    h ^= h >> 16;
    return h & (HASH_SIZE - 1);
}

int getId(int x, int* size) {
    unsigned int pos = hashValue(x);

    while (keys[pos] != -1 && keys[pos] != x) {
        pos = (pos + 1) & (HASH_SIZE - 1);
    }

    if (keys[pos] == -1) {
        keys[pos] = x;
        ids[pos] = (*size);
        values[(*size)++] = x;
    }

    return ids[pos];
}

int** validArrangement(int** pairs, int pairsSize,
                       int* pairsColSize,
                       int* returnSize,
                       int** returnColumnSizes) {

    int n = pairsSize;
    int size = 0;

    memset(keys, -1, sizeof(keys));

    // Initialize graph
    for (int i = 0; i < MAXV; i++) {
        head[i] = -1;
        indegree[i] = 0;
        outdegree[i] = 0;
    }

    // Build graph using hash map
    for (int i = 0; i < n; i++) {
        int u = getId(pairs[i][0], &size);
        int v = getId(pairs[i][1], &size);

        to[i] = v;
        nextEdge[i] = head[u];
        head[u] = i;

        outdegree[u]++;
        indegree[v]++;
    }

    // Find Eulerian path starting vertex
    int start = 0;

    for (int i = 0; i < size; i++) {
        if (outdegree[i] > indegree[i]) {
            start = i;
            break;
        }
    }

    // Iterative Hierholzer's algorithm
    int top = 0;
    int pathSize = 0;

    stack[top++] = start;

    while (top > 0) {
        int u = stack[top - 1];

        if (head[u] != -1) {
            int edge = head[u];

            head[u] = nextEdge[edge];

            stack[top++] = to[edge];
        } else {
            path[pathSize++] = stack[--top];
        }
    }

    // Construct answer in reverse path order
    int** ans = malloc(n * sizeof(int*));
    *returnColumnSizes = malloc(n * sizeof(int));

    for (int i = 0; i < n; i++) {
        ans[i] = malloc(2 * sizeof(int));

        ans[i][0] = values[path[n - i]];
        ans[i][1] = values[path[n - i - 1]];

        (*returnColumnSizes)[i] = 2;
    }

    *returnSize = n;

    return ans;
}