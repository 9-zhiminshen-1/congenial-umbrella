#ifndef GRAPH_H
#define GRAPH_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_VERTEX_NUM 20
#define MAX_NAME_BYTES 64
#define INF 32767

typedef struct EdgeNode {
    int adjvex;
    int weight;
    struct EdgeNode *next;
} EdgeNode;

typedef struct VertexNode {
    char name[MAX_NAME_BYTES];
    EdgeNode *firstEdge;
} VertexNode;

typedef struct Graph {
    int vertexCount;
    int edgeCount;
    VertexNode vertices[MAX_VERTEX_NUM];
} Graph;

void CreateGraph(Graph *g);
int AddVertex(Graph *g, const char *name);
int GetVertexIndex(const Graph *g, const char *name);
int AddEdge(Graph *g, const char *nameU, const char *nameV, int weight);
void PrintAdjacencyMatrix(const Graph *g);
void DFSTraversal(const Graph *g, const char *startName);
void DetectCycle(const Graph *g);
void Dijkstra(const Graph *g, const char *startName, const char *endName);

#endif // GRAPH_H
