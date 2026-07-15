#include "graph.h"

static void TrimNewline(char *s) {
    size_t len = strlen(s);
    if (len == 0) {
        return;
    }
    if (s[len - 1] == '\n' || s[len - 1] == '\r') {
        s[len - 1] = '\0';
    }
    if (len > 1 && (s[len - 2] == '\r' || s[len - 2] == '\n')) {
        s[len - 2] = '\0';
    }
}

static void InitializeSampleGraph(Graph *g) {
    CreateGraph(g);
    AddVertex(g, "湖光岩东门");
    AddVertex(g, "玛珥湖观景台");
    AddVertex(g, "火山地质遗址");
    AddVertex(g, "东海岛龙海天");
    AddVertex(g, "特呈岛红树林");
    AddVertex(g, "金沙湾海滨浴场");
    AddVertex(g, "湛江海鲜城");
    AddVertex(g, "霞山步行街");
    AddEdge(g, "湖光岩东门", "玛珥湖观景台", 300);
    AddEdge(g, "湖光岩东门", "火山地质遗址", 500);
    AddEdge(g, "玛珥湖观景台", "火山地质遗址", 400);
    AddEdge(g, "火山地质遗址", "特呈岛红树林", 8000);
    AddEdge(g, "特呈岛红树林", "金沙湾海滨浴场", 6500);
    AddEdge(g, "金沙湾海滨浴场", "湛江海鲜城", 1200);
    AddEdge(g, "湛江海鲜城", "霞山步行街", 900);
    AddEdge(g, "霞山步行街", "东海岛龙海天", 25000);
    AddEdge(g, "金沙湾海滨浴场", "东海岛龙海天", 22000);
}

static int ReadMenuOption(void) {
    char line[128];
    char *endptr;
    long value;
    if (fgets(line, sizeof(line), stdin) == NULL) {
        return -1;
    }
    TrimNewline(line);
    value = strtol(line, &endptr, 10);
    if (endptr == line || *endptr != '\0') {
        return -1;
    }
    return (int)value;
}

static void ReadString(const char *prompt, char *buffer, size_t size) {
    printf("%s", prompt);
    if (fgets(buffer, size, stdin) != NULL) {
        TrimNewline(buffer);
    } else {
        buffer[0] = '\0';
    }
}

int main(void) {
    Graph graph;
    int initialized = 0;
    int running = 1;
    char buffer[128];
    int option;

    CreateGraph(&graph);
    while (running) {
        printf("\n========== 湛江滨海景区导航引擎 ==========\n");
        printf("1. 初始化湛江景点拓扑数据\n");
        printf("2. 打印邻接矩阵视图\n");
        printf("3. 执行DFS游览路线规划 (输入起点)\n");
        printf("4. 检测游览路线中是否存在环路\n");
        printf("5. 查询两景点间最短路径 (Dijkstra)\n");
        printf("0. 退出系统\n");
        printf("========================================\n");
        printf("请输入选项: ");
        option = ReadMenuOption();
        if (option < 0) {
            printf("输入无效，请输入数字选项。\n");
            continue;
        }
        switch (option) {
            case 1:
                InitializeSampleGraph(&graph);
                initialized = 1;
                printf("已初始化湛江景点拓扑数据，共 %d 个景点。\n", graph.vertexCount);
                break;
            case 2:
                if (!initialized) {
                    printf("请先选择 1 初始化数据。\n");
                    break;
                }
                PrintAdjacencyMatrix(&graph);
                break;
            case 3:
                if (!initialized) {
                    printf("请先选择 1 初始化数据。\n");
                    break;
                }
                ReadString("请输入起点景点名称: ", buffer, sizeof(buffer));
                if (buffer[0] == '\0') {
                    printf("输入为空，请重新输入。\n");
                    break;
                }
                DFSTraversal(&graph, buffer);
                break;
            case 4:
                if (!initialized) {
                    printf("请先选择 1 初始化数据。\n");
                    break;
                }
                DetectCycle(&graph);
                break;
            case 5:
                if (!initialized) {
                    printf("请先选择 1 初始化数据。\n");
                    break;
                }
                ReadString("请输入起点景点名称: ", buffer, sizeof(buffer));
                if (buffer[0] == '\0') {
                    printf("输入为空，请重新输入。\n");
                    break;
                }
                {
                    char startName[128];
                    char endName[128];
                    strncpy(startName, buffer, sizeof(startName) - 1);
                    startName[sizeof(startName) - 1] = '\0';
                    ReadString("请输入终点景点名称: ", endName, sizeof(endName));
                    if (endName[0] == '\0') {
                        printf("输入为空，请重新输入。\n");
                        break;
                    }
                    Dijkstra(&graph, startName, endName);
                }
                break;
            case 0:
                running = 0;
                printf("退出系统，再见！\n");
                break;
            default:
                printf("选项不存在，请输入 0-5。\n");
                break;
        }
    }
    return 0;
}
