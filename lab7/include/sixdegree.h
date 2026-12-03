#ifndef SIX_DEGREE_H
#define SIX_DEGREE_H

/* 六度空间：最大允许距离 */
#define MAX_DEGREE 6

/* 邻接表边结点 */
typedef struct EdgeNode {
    int adjvex;
    struct EdgeNode *next;
} EdgeNode;

/* 无向图（邻接表） */
typedef struct {
    EdgeNode **heads;   /* 邻接表头指针数组，下标 1..n */
    int        n;       /* 顶点数 */
} SixDegreeGraph;

/* ---- 接口声明 ---- */
void sdg_init(SixDegreeGraph *g, int n);
void sdg_add_edge(SixDegreeGraph *g, int u, int v);
int  sdg_count_within_six(const SixDegreeGraph *g, int start);
void sdg_report(const SixDegreeGraph *g);
void sdg_destroy(SixDegreeGraph *g);

#endif /* SIX_DEGREE_H */