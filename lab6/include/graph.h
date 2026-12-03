#ifndef GRAPH_H
#define GRAPH_H

#define MVNum  100          /* 最大顶点数 */
#define MaxInt 32767        /* 表示"无穷大" */

/* 邻接矩阵存储的有向图 */
typedef struct {
    char vex[MVNum];                /* 顶点表：城市名字 */
    int  arcs[MVNum][MVNum];        /* 邻接矩阵：边的权值 */
    int  vexnum;                    /* 顶点数 */
    int  arcnum;                    /* 边数   */
} AMGraph;

/* 初始化图：邻接矩阵置为 MaxInt（对角线为 0） */
void InitGraph(AMGraph *G, int n, int m);

/* 插入有向边 u->v，权值 w；若重边则保留较小者 */
void InsertArc(AMGraph *G, int u, int v, int w);

/* 根据城市名查找其在顶点表中的下标，找不到返回 -1 */
int  LocateVex(const AMGraph *G, char name);

#endif /* GRAPH_H */