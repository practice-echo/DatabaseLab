#include "sixdegree.h"
#include <stdio.h>

int main(void)
{
    int n, m;
    /* 多组数据，n 与 m 均为 0 时结束 */
    while (scanf("%d %d", &n, &m) == 2 && (n != 0 || m != 0)) {
        SixDegreeGraph g;
        sdg_init(&g, n);

        for (int i = 0; i < m; ++i) {
            int a, b;
            scanf("%d %d", &a, &b);
            sdg_add_edge(&g, a, b);             /* 无向边，互相认识 */
        }

        sdg_report(&g);
        sdg_destroy(&g);
    }
    return 0;
}