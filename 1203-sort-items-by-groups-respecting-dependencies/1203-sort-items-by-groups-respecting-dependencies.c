
#include <stdlib.h>

int* topoSort(int nodes, int* head, int* to, int* next,
              int edges, int* indegree, int* count) {
    int* queue = malloc(nodes * sizeof(int));
    int* order = malloc(nodes * sizeof(int));

    int front = 0, rear = 0;
    *count = 0;

    for (int i = 0; i < nodes; i++) {
        if (indegree[i] == 0) {
            queue[rear++] = i;
        }
    }

    while (front < rear) {
        int u = queue[front++];
        order[(*count)++] = u;

        for (int e = head[u]; e != -1; e = next[e]) {
            int v = to[e];

            indegree[v]--;

            if (indegree[v] == 0) {
                queue[rear++] = v;
            }
        }
    }

    free(queue);

    if (*count != nodes) {
        free(order);
        return NULL;
    }

    return order;
}

int* sortItems(int n, int m, int* group, int groupSize,
               int** beforeItems, int beforeItemsSize,
               int* beforeItemsColSize, int* returnSize) {

    *returnSize = 0;

    // Give every ungrouped item its own group.
    int groups = m;

    for (int i = 0; i < n; i++) {
        if (group[i] == -1) {
            group[i] = groups++;
        }
    }

    // Count item edges and group edges.
    int itemEdges = 0, groupEdges = 0;

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < beforeItemsColSize[i]; j++) {
            int u = beforeItems[i][j];

            itemEdges++;

            if (group[u] != group[i]) {
                groupEdges++;
            }
        }
    }

    // Build item graph.
    int* itemHead = malloc(n * sizeof(int));
    int* itemTo = malloc((itemEdges > 0 ? itemEdges : 1) * sizeof(int));
    int* itemNext = malloc((itemEdges > 0 ? itemEdges : 1) * sizeof(int));
    int* itemIndegree = calloc(n, sizeof(int));

    // Build group graph.
    int* groupHead = malloc(groups * sizeof(int));
    int* groupTo = malloc((groupEdges > 0 ? groupEdges : 1) * sizeof(int));
    int* groupNext = malloc((groupEdges > 0 ? groupEdges : 1) * sizeof(int));
    int* groupIndegree = calloc(groups, sizeof(int));

    for (int i = 0; i < n; i++) {
        itemHead[i] = -1;
    }

    for (int i = 0; i < groups; i++) {
        groupHead[i] = -1;
    }

    int ie = 0, ge = 0;

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < beforeItemsColSize[i]; j++) {
            int u = beforeItems[i][j];

            // Item edge: u -> i
            itemTo[ie] = i;
            itemNext[ie] = itemHead[u];
            itemHead[u] = ie++;
            itemIndegree[i]++;

            // Group edge: group[u] -> group[i]
            if (group[u] != group[i]) {
                int a = group[u];
                int b = group[i];

                groupTo[ge] = b;
                groupNext[ge] = groupHead[a];
                groupHead[a] = ge++;
                groupIndegree[b]++;
            }
        }
    }

    // Topologically sort both graphs.
    int itemCount, groupCount;

    int* itemOrder = topoSort(
        n, itemHead, itemTo, itemNext,
        ie, itemIndegree, &itemCount
    );

    int* groupOrder = topoSort(
        groups, groupHead, groupTo, groupNext,
        ge, groupIndegree, &groupCount
    );

    int* answer = malloc(n * sizeof(int));

    if (itemOrder == NULL || groupOrder == NULL) {
        free(itemOrder);
        free(groupOrder);
        free(answer);
        answer = malloc(sizeof(int));
        *returnSize = 0;
    } else {
        // Collect items belonging to each group
        // in their topological order.
        int* groupItems = malloc(n * sizeof(int));
        int* groupCountItems = calloc(groups, sizeof(int));
        int* offset = calloc(groups, sizeof(int));

        for (int i = 0; i < n; i++) {
            groupCountItems[group[i]]++;
        }

        for (int i = 1; i < groups; i++) {
            offset[i] = offset[i - 1] + groupCountItems[i - 1];
        }

        int* position = malloc(groups * sizeof(int));

        for (int i = 0; i < groups; i++) {
            position[i] = offset[i];
        }

        for (int i = 0; i < n; i++) {
            int u = itemOrder[i];
            groupItems[position[group[u]]++] = u;
        }

        // Output groups in topological order.
        int k = 0;

        for (int i = 0; i < groups; i++) {
            int g = groupOrder[i];

            for (int j = offset[g];
                 j < offset[g] + groupCountItems[g]; j++) {
                answer[k++] = groupItems[j];
            }
        }

        *returnSize = k;

        free(groupItems);
        free(groupCountItems);
        free(offset);
        free(position);
        free(itemOrder);
        free(groupOrder);
    }

    free(itemHead);
    free(itemTo);
    free(itemNext);
    free(itemIndegree);

    free(groupHead);
    free(groupTo);
    free(groupNext);
    free(groupIndegree);

    return answer;
}
