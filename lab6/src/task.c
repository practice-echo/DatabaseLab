#include <stdio.h>
#include "graph.h"
#include "dijkstra.h"
#include "task.h"

/* 1：输出时字符间带空格（如 A B C）；0：紧凑输出（如 ABC） */
#define SEPARATE_BY_SPACE 1

int SolveOneCase(void)
{
    AMGraph G;
    int  n, m, i, d, u, v, len, dist;
    int  path[MVNum];
    char ch, s, t;

    if (scanf("%d %d", &n, &m) != 2)  return 0;   /* 输入结束 */
    if (n == 0 && m == 0)             return 0;   /* 约定的终止标志 */

    if (n > MVNum) n = MVNum;                     /* 安全保护 */

    /* 1. 建图 */
    InitGraph(&G, n, m);

    /* 2. 顶点表（逐字符读入，自动跳过空白） */
    for (i = 0; i < n; i++) {
        if (scanf(" %c", &ch) != 1) return 0;
        G.vex[i] = ch;
    }

    /* 3. m 条有向边 */
    for (i = 0; i < m; i++) {
        if (scanf(" %c %c %d", &s, &t, &d) != 3) break;
        u = LocateVex(&G, s);
        v = LocateVex(&G, t);
        InsertArc(&G, u, v, d);
    }

    /* 4. 起点与终点 */
    if (scanf(" %c %c", &s, &t) != 2) return 0;

    /* 5. 求解 */
    len = DijkstraShortestPath(&G,
                               LocateVex(&G, s),
                               LocateVex(&G, t),
                               path, &dist);

    /* 6. 输出两行 */
    if (len < 0) {
        printf("-1\nNo Path\n");
    } else {
        printf("%d\n", dist);
        for (i = 0; i < len; i++) {
#if SEPARATE_BY_SPACE
            if (i > 0) printf(" ");
#endif
            printf("%c", G.vex[path[i]]);
        }
        printf("\n");
    }
    return 1;
}