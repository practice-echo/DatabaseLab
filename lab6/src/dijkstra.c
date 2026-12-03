#include "dijkstra.h"

int DijkstraShortestPath(const AMGraph *G, int src, int dst,
                         int *path, int *distOut)
{
    int n = G->vexnum;
    int dist[MVNum];        /* 源点到各点的当前最短距离 */
    int prev[MVNum];        /* 最短路径上各点的直接前驱 */
    int visited[MVNum];     /* 是否已求出最短路径 */
    int tmp[MVNum];         /* 逆序暂存路径 */
    int i, v, w, min, len, cur;

    if (src < 0 || dst < 0 || src >= n || dst >= n)
        return -1;

    /* 初始化 */
    for (i = 0; i < n; i++) {
        dist[i]    = G->arcs[src][i];
        prev[i]    = (dist[i] < MaxInt) ? src : -1;
        visited[i] = 0;
    }
    dist[src]    = 0;
    prev[src]    = -1;
    visited[src] = 1;

    /* 主循环：每次确定一个最近顶点 */
    for (i = 1; i < n; i++) {
        v = -1;
        min = MaxInt;
        for (w = 0; w < n; w++)
            if (!visited[w] && dist[w] < min) {
                min = dist[w];
                v = w;
            }
        if (v == -1) break;         /* 剩余顶点均不可达 */
        visited[v] = 1;
        if (v == dst) break;        /* 实验要求：终点确定后即可终止 */

        /* 松弛 */
        for (w = 0; w < n; w++)
            if (!visited[w] && G->arcs[v][w] < MaxInt &&
                dist[v] + G->arcs[v][w] < dist[w]) {
                dist[w] = dist[v] + G->arcs[v][w];
                prev[w] = v;
            }
    }

    if (dist[dst] >= MaxInt)        /* 不可达 */
        return -1;

    /* 回溯路径 */
    len = 0;
    cur = dst;
    while (cur != -1 && len < n) {
        tmp[len++] = cur;
        if (cur == src) break;
        cur = prev[cur];
    }
    if (cur != src)                 /* 路径链断裂（理论上不会发生） */
        return -1;

    for (i = 0; i < len; i++)       /* 反转得到正序路径 */
        path[i] = tmp[len - 1 - i];

    *distOut = dist[dst];
    return len;
}