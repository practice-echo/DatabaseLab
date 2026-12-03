#ifndef DIJKSTRA_H
#define DIJKSTRA_H

#include "graph.h"

/*
 * 求 src -> dst 的最短路径（Dijkstra，找到 dst 即提前结束）
 *   path    : 输出参数，按顺序存放路径上各顶点的下标
 *   distOut : 输出参数，最短路径长度
 * 返回值：路径上的顶点个数（>=1）；若不可达返回 -1
 */
int DijkstraShortestPath(const AMGraph *G, int src, int dst,
                         int *path, int *distOut);

#endif /* DIJKSTRA_H */