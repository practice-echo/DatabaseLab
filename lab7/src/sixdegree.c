#include "sixdegree.h"
#include <stdio.h>
#include <stdlib.h>

/* ---------- 建图 ---------- */
void sdg_init(SixDegreeGraph *g, int n)
{
    g->n = n;
    g->heads = (EdgeNode **)calloc((size_t)n + 1, sizeof(EdgeNode *));
}

void sdg_add_edge(SixDegreeGraph *g, int u, int v)
{
    EdgeNode *e = (EdgeNode *)malloc(sizeof(EdgeNode));
    e->adjvex = v; e->next = g->heads[u]; g->heads[u] = e;

    e = (EdgeNode *)malloc(sizeof(EdgeNode));
    e->adjvex = u; e->next = g->heads[v]; g->heads[v] = e;
}

/* ---------- BFS：与 start 距离 <= 6 的结点数（含自身） ---------- */
int sdg_count_within_six(const SixDegreeGraph *g, int start)
{
    int n = g->n;
    int *dist  = (int *)malloc(((size_t)n + 1) * sizeof(int));
    int *queue = (int *)malloc(((size_t)n + 1) * sizeof(int));
    for (int i = 0; i <= n; ++i) dist[i] = -1;

    int front = 0, rear = 0;
    dist[start] = 0;
    queue[rear++] = start;

    int cnt = 0;
    while (front < rear) {
        int u = queue[front++];
        ++cnt;                                  /* 出队即计数，含自身 */

        if (dist[u] == MAX_DEGREE) continue;    /* 第 6 层不再扩展 */

        for (EdgeNode *e = g->heads[u]; e; e = e->next) {
            int v = e->adjvex;
            if (dist[v] == -1) {                /* 未访问 */
                dist[v] = dist[u] + 1;
                queue[rear++] = v;
            }
        }
    }
    free(dist);
    free(queue);
    return cnt;
}

/* ---------- 按 "编号: 百分比%" 输出 ---------- */
void sdg_report(const SixDegreeGraph *g)
{
    for (int i = 1; i <= g->n; ++i) {
        int cnt = sdg_count_within_six(g, i);
        printf("%d: %.2f%%\n", i, 100.0 * cnt / g->n);
    }
}

/* ---------- 释放 ---------- */
void sdg_destroy(SixDegreeGraph *g)
{
    for (int i = 1; i <= g->n; ++i) {
        EdgeNode *e = g->heads[i];
        while (e) { EdgeNode *t = e->next; free(e); e = t; }
    }
    free(g->heads);
    g->heads = NULL;
    g->n = 0;
}