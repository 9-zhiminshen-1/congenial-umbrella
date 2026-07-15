#include "graph.h"

static int ByteLength(const char *s) {
    return (int)strlen(s);
}

void CreateGraph(Graph *g) {
    int i;
    g->vertexCount = 0;
    g->edgeCount = 0;
    for (i = 0; i < MAX_VERTEX_NUM; ++i) {
        g->vertices[i].name[0] = '\0';
        g->vertices[i].firstEdge = NULL;
    }
}

int AddVertex(Graph *g, const char *name) {
    int i;
    if (g->vertexCount >= MAX_VERTEX_NUM) {
        return -1;
    }
    if (ByteLength(name) > 20) {
        return -2;
    }
    if (GetVertexIndex(g, name) != -1) {
        return -3;
    }
    i = g->vertexCount;
    strncpy(g->vertices[i].name, name, MAX_NAME_BYTES - 1);
    g->vertices[i].name[MAX_NAME_BYTES - 1] = '\0';
    g->vertices[i].firstEdge = NULL;
    g->vertexCount++;
    return i;
}

int GetVertexIndex(const Graph *g, const char *name) {
    int i;
    for (i = 0; i < g->vertexCount; ++i) {
        if (strcmp(g->vertices[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

static EdgeNode *CreateEdge(int adjvex, int weight) {
    EdgeNode *edge = (EdgeNode *)malloc(sizeof(EdgeNode));
    if (edge == NULL) {
        return NULL;
    }
    edge->adjvex = adjvex;
    edge->weight = weight;
    edge->next = NULL;
    return edge;
}

int AddEdge(Graph *g, const char *nameU, const char *nameV, int weight) {
    int u = GetVertexIndex(g, nameU);
    int v = GetVertexIndex(g, nameV);
    if (u < 0 || v < 0) {
        return -1;
    }
    if (u == v) {
        return -2;
    }
    EdgeNode *edgeUV = CreateEdge(v, weight);
    EdgeNode *edgeVU = CreateEdge(u, weight);
    if (edgeUV == NULL || edgeVU == NULL) {
        free(edgeUV);
        free(edgeVU);
        return -3;
    }
    edgeUV->next = g->vertices[u].firstEdge;
    g->vertices[u].firstEdge = edgeUV;
    edgeVU->next = g->vertices[v].firstEdge;
    g->vertices[v].firstEdge = edgeVU;
    g->edgeCount++;
    return 0;
}

static void ConvertToAdjacencyMatrix(const Graph *g, int matrix[MAX_VERTEX_NUM][MAX_VERTEX_NUM]) {
    int i, j;
    for (i = 0; i < g->vertexCount; ++i) {
        for (j = 0; j < g->vertexCount; ++j) {
            if (i == j) {
                matrix[i][j] = 0;
            } else {
                matrix[i][j] = INF;
            }
        }
    }
    for (i = 0; i < g->vertexCount; ++i) {
        EdgeNode *edge = g->vertices[i].firstEdge;
        while (edge != NULL) {
            matrix[i][edge->adjvex] = edge->weight;
            edge = edge->next;
        }
    }
}

void PrintAdjacencyMatrix(const Graph *g) {
    int matrix[MAX_VERTEX_NUM][MAX_VERTEX_NUM];
    int i, j;
    if (g->vertexCount == 0) {
        printf("图尚未初始化，请先创建拓扑数据。\n");
        return;
    }
    ConvertToAdjacencyMatrix(g, matrix);
    printf("\n邻接矩阵视图（不可达显示 INF）：\n");
    printf("%-14s", "");
    for (i = 0; i < g->vertexCount; ++i) {
        printf("%-14s", g->vertices[i].name);
    }
    printf("\n");
    for (i = 0; i < g->vertexCount; ++i) {
        printf("%-14s", g->vertices[i].name);
        for (j = 0; j < g->vertexCount; ++j) {
            if (matrix[i][j] == INF) {
                printf("%-14s", "INF");
            } else {
                printf("%-14d", matrix[i][j]);
            }
        }
        printf("\n");
    }
    printf("\n说明：行列对应景点名称，可直观展示全局拓扑。\n");
}

static void DFSVisit(const Graph *g, int v, int visited[]) {
    EdgeNode *edge;
    visited[v] = 1;
    printf("%s ", g->vertices[v].name);
    edge = g->vertices[v].firstEdge;
    while (edge != NULL) {
        if (!visited[edge->adjvex]) {
            DFSVisit(g, edge->adjvex, visited);
        }
        edge = edge->next;
    }
}

void DFSTraversal(const Graph *g, const char *startName) {
    int visited[MAX_VERTEX_NUM] = {0};
    int start = GetVertexIndex(g, startName);
    int i;
    if (g->vertexCount == 0) {
        printf("图尚未初始化，请先创建拓扑数据。\n");
        return;
    }
    if (start < 0) {
        printf("景点 '%s' 不存在，请检查输入。\n", startName);
        return;
    }
    printf("\n从 %s 开始的 DFS 遍历序列：\n", startName);
    DFSVisit(g, start, visited);
    for (i = 0; i < g->vertexCount; ++i) {
        if (!visited[i]) {
            DFSVisit(g, i, visited);
        }
    }
    printf("\n");
}

static int PrintCyclePath(const Graph *g, int path[], int depth, int target) {
    int i;
    int startIndex = -1;
    for (i = 0; i <= depth; ++i) {
        if (path[i] == target) {
            startIndex = i;
            break;
        }
    }
    if (startIndex == -1) {
        return 0;
    }
    printf("发现环路：");
    for (i = startIndex; i <= depth; ++i) {
        printf("%s", g->vertices[path[i]].name);
        if (i < depth) {
            printf(" -> ");
        }
    }
    printf(" -> %s\n", g->vertices[target].name);
    return 1;
}

static int DFSDetectCycle(const Graph *g, int v, int parent, int visited[], int path[], int depth) {
    EdgeNode *edge;
    int found;
    visited[v] = 1;
    path[depth] = v;
    edge = g->vertices[v].firstEdge;
    while (edge != NULL) {
        if (!visited[edge->adjvex]) {
            found = DFSDetectCycle(g, edge->adjvex, v, visited, path, depth + 1);
            if (found) {
                return 1;
            }
        } else if (edge->adjvex != parent) {
            if (depth + 1 >= 3) {
                PrintCyclePath(g, path, depth, edge->adjvex);
                return 1;
            }
        }
        edge = edge->next;
    }
    return 0;
}

void DetectCycle(const Graph *g) {
    int visited[MAX_VERTEX_NUM] = {0};
    int path[MAX_VERTEX_NUM];
    int i;
    if (g->vertexCount == 0) {
        printf("图尚未初始化，请先创建拓扑数据。\n");
        return;
    }
    for (i = 0; i < g->vertexCount; ++i) {
        if (!visited[i]) {
            if (DFSDetectCycle(g, i, -1, visited, path, 0)) {
                return;
            }
        }
    }
    printf("未发现环路。\n");
}

void Dijkstra(const Graph *g, const char *startName, const char *endName) {
    int dist[MAX_VERTEX_NUM];
    int prev[MAX_VERTEX_NUM];
    int visited[MAX_VERTEX_NUM] = {0};
    int start = GetVertexIndex(g, startName);
    int end = GetVertexIndex(g, endName);
    int i, j, u;
    if (g->vertexCount == 0) {
        printf("图尚未初始化，请先创建拓扑数据。\n");
        return;
    }
    if (start < 0 || end < 0) {
        printf("起点或终点不存在，请检查输入。\n");
        return;
    }
    for (i = 0; i < g->vertexCount; ++i) {
        dist[i] = INF;
        prev[i] = -1;
    }
    dist[start] = 0;
    for (i = 0; i < g->vertexCount; ++i) {
        u = -1;
        for (j = 0; j < g->vertexCount; ++j) {
            if (!visited[j] && (u == -1 || dist[j] < dist[u])) {
                u = j;
            }
        }
        if (u == -1 || dist[u] == INF) {
            break;
        }
        visited[u] = 1;
        for (EdgeNode *edge = g->vertices[u].firstEdge; edge != NULL; edge = edge->next) {
            if (!visited[edge->adjvex] && dist[u] != INF) {
                if (dist[edge->adjvex] > dist[u] + edge->weight) {
                    dist[edge->adjvex] = dist[u] + edge->weight;
                    prev[edge->adjvex] = u;
                }
            }
        }
    }
    if (dist[end] == INF) {
        printf("从 %s 到 %s 的最短路径：不可达\n", startName, endName);
        return;
    }
    int path[MAX_VERTEX_NUM];
    int count = 0;
    j = end;
    while (j != -1 && count < g->vertexCount) {
        path[count++] = j;
        j = prev[j];
    }
    printf("\n最短距离：%d 米\n", dist[end]);
    printf("路径：");
    for (j = count - 1; j >= 0; --j) {
        printf("%s", g->vertices[path[j]].name);
        if (j > 0) {
            printf(" -> ");
        }
    }
    printf("\n");
}
