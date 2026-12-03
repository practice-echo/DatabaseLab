#include "graph.h"

void InitGraph(AMGraph *G, int n, int m)
{
    int i, j;
    G->vexnum = n;
    G->arcnum = m;
    for (i = 0; i < n; i++)
        for (j = 0; j < n; j++)
            G->arcs[i][j] = (i == j) ? 0 : MaxInt;
}

void InsertArc(AMGraph *G, int u, int v, int w)
{
    if (u < 0 || v < 0 || u >= G->vexnum || v >= G->vexnum)
        return;
    if (w < G->arcs[u][v])          /* 有重边时取最短的那条 */
        G->arcs[u][v] = w;
}

int LocateVex(const AMGraph *G, char name)
{
    int i;
    for (i = 0; i < G->vexnum; i++)
        if (G->vex[i] == name)
            return i;
    return -1;
}