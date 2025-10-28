#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <time.h>
typedef struct listNode *adjListNode;
struct listNode{
    int dest;
    int weight;
    adjListNode next;
};
typedef struct city City;
struct city{
    char name[30];
    adjListNode head;
};
typedef struct graph Graph;
struct graph{
    City cities[100];
    int cityCount;
};
typedef struct heapNode HeapNode;
struct heapNode{
    int vertex;
    int key;
};
typedef struct minHeap MinHeap;
struct minHeap{
    HeapNode *array[100];
    int position[100];
    int size;
};
typedef struct edge Edge;
struct edge{
    int src;
    int dest;
    int weight;
};
typedef struct unionFind UnionFind;
struct unionFind{
    int parent[100];
    int rank[100];
    int size;
};
void printMenu(Graph *graph);
void loadCities(Graph *graph);
adjListNode createAdjListNode(int dest, int weight);
Graph* createGraph();
int findCity(Graph *graph, char name[30]);
int addCity(Graph *graph, char name[30]);
void addEdge(Graph *graph, char sourceCity[30], char destinationCity[30], int weight);
void freeGraph(Graph *graph);
void printGraphInfo(Graph *graph);
MinHeap *createMinHeap();
void swapHeapNodes(HeapNode **a, HeapNode **b);
void Heapify(MinHeap *heap, int index);
int isInMinHeap(MinHeap *heap, int V);
HeapNode *extractMin(MinHeap* heap);
void decreaseKey(MinHeap *heap, int v, int key);
void applyPrims(Graph *graph, char source[30], int *totalCost, double *execTime);
void applyKruskal(Graph *graph, int *totalCost, double *execTime);
UnionFind* createUnionFind(int n);
int findParent(UnionFind *uf, int x);
void unionSets(UnionFind *uf, int x, int y);
int compareEdges(Edge *a, Edge *b);
void freeUnionFind(UnionFind *uf);
void compareAlgorithms(Graph *graph, char source[30]);
int main()
{
    Graph *graph = createGraph();
    printMenu(graph);
    freeGraph(graph);
    return 0;
}
void printMenu(Graph *graph){
    int op = 0;
    char sourceC[30];
    int kruskalCost = 0;
    double kruskalTime = 0.0;
    int primCost = 0;
    double primTime = 0.0;
    while(op!=5){
        printf("Enter your selection:\n");
        printf("1. Load cities.\n");
        printf("2. Apply Prim's Algorithm.\n");
        printf("3. Apply Kruskal's Algorithm.\n");
        printf("4. Compare the two algorithms.\n");
        printf("5. Exit.\n");
        scanf("%d", &op);
        switch(op){
    case 1:
        loadCities(graph);
        break;
    case 2:
        printf("Enter source city name:\n");
        getchar();
        fgets(sourceC, sizeof(sourceC),stdin);
        sourceC[strlen(sourceC)-1]='\0';
        applyPrims(graph, sourceC, &primCost, &primTime);
        break;
    case 3:
        applyKruskal(graph, &kruskalCost, &kruskalTime);
        break;
    case 4:
        printf("Enter source city name:\n");
        getchar();
        fgets(sourceC, sizeof(sourceC),stdin);
        sourceC[strlen(sourceC)-1]='\0';
        compareAlgorithms(graph, sourceC);
        break;
    case 5:
        printf("Goodbye!\n");
        break;
    default:
        printf("Invalid input!\n");
        }
    }
}
void loadCities(Graph *graph){
    FILE *ptr_in;
    ptr_in = fopen("cities.txt", "r");
    if(ptr_in==NULL){
        printf("Error opening file!\n");
        return;
    }
    char line[100];
    char from[30], to[30];
    int weight;
    while(fgets(line, sizeof(line), ptr_in)){
        char *token = strtok(line, "#");
        strcpy(from, token);
        token = strtok(NULL, "#");
        strcpy(to, token);
        token = strtok(NULL, "#");
        weight = atoi(token);
        if(findCity(graph, from)==-1){
            addCity(graph, from);
        }
        if(findCity(graph, to)==-1){
            addCity(graph, to);
        }
        addEdge(graph, from, to, weight);
    }
    printf("Cities loaded successfully!\n");
    printGraphInfo(graph);
    fclose(ptr_in);
}
adjListNode createAdjListNode(int dest, int weight){
    adjListNode node = (adjListNode)malloc(sizeof(struct listNode));
    node->dest = dest;
    node->weight = weight;
    node->next = NULL;
    return node;
}
int findCity(Graph *graph, char name[30]){
    for(int i=0;i<graph->cityCount;i++){
        if(strcmp(graph->cities[i].name,name)==0) return i;
    }
    return -1;
}
int addCity(Graph *graph, char name[30]){
    if(graph->cityCount>=100) return -1;
    strncpy(graph->cities[graph->cityCount].name, name, 29);
    graph->cities[graph->cityCount].name[29]='\0';
    graph->cities[graph->cityCount].head=NULL;
    return graph->cityCount++;
}
void addEdge(Graph *graph, char sourceCity[30], char destinationCity[30], int weight){
    int sourceCityIndex = findCity(graph, sourceCity);
    int destinationCityIndex = findCity(graph, destinationCity);
    if(sourceCityIndex==-1 || destinationCityIndex==-1){
        printf("Error adding route between the cities!\n");
        return;
    }
    adjListNode node1 = createAdjListNode(destinationCityIndex, weight);
    node1->next = graph->cities[sourceCityIndex].head;
    graph->cities[sourceCityIndex].head = node1;
    adjListNode node2 = createAdjListNode(sourceCityIndex, weight);
    node2->next = graph->cities[destinationCityIndex].head;
    graph->cities[destinationCityIndex].head = node2;
}
void freeGraph(Graph *graph){
    for(int i=0;i<graph->cityCount;i++){
        adjListNode current = graph->cities[i].head;
        while(current!=NULL){
            adjListNode temp = current;
            current = current->next;
            free(temp);
        }
    }
    free(graph);
}
Graph *createGraph(){
    Graph *graph = (Graph*)malloc(sizeof(Graph));
    graph->cityCount=0;
    for(int i=0;i<100;i++){
        graph->cities[i].head=NULL;
        graph->cities[i].name[0]='\0';
    }
    return graph;
}
void printGraphInfo(Graph *graph){
    int edges = 0;
    for(int i=0;i<graph->cityCount;i++){
        adjListNode current = graph->cities[i].head;
        while(current!=NULL){
            edges++;
            current = current->next;
        }
    }
    printf("The graph's order is %d\n", graph->cityCount);
    printf("The graph's size is %d\n", edges/2);
}
MinHeap *createMinHeap(){
    MinHeap *heap = (MinHeap*)malloc(sizeof(MinHeap));
    heap->size=0;
    for(int i=0;i<100;i++){
        heap->array[i]=NULL;
        heap->position[i]=-1;
    }
    return heap;
}
void swapHeapNodes(HeapNode **a, HeapNode **b){
    HeapNode *temp = *a;
    *a = *b;
    *b = temp;
}
void Heapify(MinHeap *heap, int index){
    int smallest = index;
    int left = 2 * index;
    int right = 2 * index + 1;
    if(left <= heap->size && heap->array[left] != NULL && heap->array[smallest] != NULL && heap->array[left]->key < heap->array[smallest]->key){
        smallest = left;
    }
    if(right <= heap->size && heap->array[right] != NULL && heap->array[smallest] != NULL && heap->array[right]->key < heap->array[smallest]->key){
        smallest = right;
    }
    if(smallest != index && heap->array[smallest] != NULL && heap->array[index] != NULL){
        HeapNode* smallestNode = heap->array[smallest];
        HeapNode* indexNode = heap->array[index];
        heap->position[smallestNode->vertex] = index;
        heap->position[indexNode->vertex] = smallest;
        swapHeapNodes(&heap->array[smallest], &heap->array[index]);
        Heapify(heap, smallest);
    }
}

int isInMinHeap(MinHeap *heap, int V){
    return heap->position[V]<=heap->size && heap->position[V]!=-1;
}
HeapNode *extractMin(MinHeap* heap){
    if(heap->size==0){
        return NULL;
    }
    HeapNode *root = heap->array[1];
    HeapNode *lastNode = heap->array[heap->size];
    heap->array[1] = lastNode;
    if(root != NULL) {
        heap->position[root->vertex] = -1;
    }
    if(lastNode != NULL) {
        heap->position[lastNode->vertex] = 1;
    }
    heap->array[heap->size] = NULL;
    heap->size--;
    if(heap->size > 0) {
        Heapify(heap, 1);
    }
    return root;
}
void decreaseKey(MinHeap *heap, int v, int key){
    if(heap->position[v]==-1) return;
    int i = heap->position[v];
    if(i<=0 || heap->array[i]==NULL) return;
    heap->array[i]->key = key;
    while(i>1 && heap->array[i]->key < heap->array[i/2]->key){
        heap->position[heap->array[i]->vertex] = i/2;
        heap->position[heap->array[i/2]->vertex]=i;
        swapHeapNodes(&heap->array[i], &heap->array[i/2]);
        i=i/2;
    }
}
void applyPrims(Graph *graph, char source[30], int *totalCost, double *execTime){
    clock_t start = clock();
    int v = graph->cityCount;
    int src = findCity(graph, source);
    if(src == -1){
        printf("Source city not found!\n");
        return;
    }
    int parent[v];
    int key[v];
    MinHeap *heap = createMinHeap();
    for(int i = 0; i < v; i++){
        key[i] = INT_MAX;
        parent[i] = -1;
        HeapNode *node = (HeapNode*)malloc(sizeof(HeapNode));
        node->vertex = i;
        node->key = key[i];
        heap->array[i+1] = node;
        heap->position[i] = i+1;
    }
    key[src] = 0;
    heap->array[heap->position[src]]->key = 0;
    heap->size = v;
    while(heap->size > 0){
        HeapNode *minNode = extractMin(heap);
        int u = minNode->vertex;
        free(minNode);
        adjListNode current = graph->cities[u].head;
        while(current != NULL){
            int vDest = current->dest;
            int weight = current->weight;
            if(isInMinHeap(heap, vDest) && weight < key[vDest]){
                key[vDest] = weight;
                parent[vDest] = u;
                decreaseKey(heap, vDest, weight);
            }
            current = current->next;
        }
    }
    printf("Resultant MST:\n");
    int total = 0;
    for(int i = 0; i < v; i++){
        if(parent[i] != -1){
            printf("%s - %s : %d\n", graph->cities[parent[i]].name, graph->cities[i].name, key[i]);
            total += key[i];
        }
    }
    clock_t end = clock();
    double time_taken = ((double)(end-start)) / CLOCKS_PER_SEC * 1000;
    printf("Total cost: %d\n", total);
    printf("Consumed time: %.3lf milliseconds\n", time_taken);
    printf("Prim's algorithm completed successfully!\n");
    *totalCost = total;
    *execTime = time_taken;
    free(heap);
}

UnionFind* createUnionFind(int n){
    UnionFind *uf = (UnionFind*)malloc(sizeof(UnionFind));
    uf->size = n;
    for(int i=0;i<n;i++){
        uf->parent[i] = i;
        uf->rank[i] = 0;
    }
    return uf;
}
int findParent(UnionFind *uf, int x){
    if(uf->parent[x] != x) {
        uf->parent[x] = findParent(uf, uf->parent[x]);
    }
    return uf->parent[x];
}
void unionSets(UnionFind *uf, int x, int y){
    int rootX = findParent(uf, x);
    int rootY = findParent(uf, y);
    if(rootX != rootY){
        if(uf->rank[rootX]<uf->rank[rootY]){
            uf->parent[rootX] = rootY;
        }
        else if(uf->rank[rootX]>uf->rank[rootY]){
            uf->parent[rootY] = rootX;
        }
        else{
            uf->parent[rootY] = rootX;
            uf->rank[rootX]++;
        }
    }
}
int compareEdges(Edge *a, Edge *b){
    return a->weight - b->weight;
}
void freeUnionFind(UnionFind *uf){
    free(uf);
}
void applyKruskal(Graph *graph, int *totalCost, double *execTime){
    clock_t start = clock();
    if(graph->cityCount == 0){
        printf("There are no cities\n");
        return;
    }
    int edgeCount = 0;
    for(int i=0;i<graph->cityCount;i++){
        adjListNode current = graph->cities[i].head;
        while(current!=NULL){
            if(i<current->dest){
                edgeCount++;
            }
            current = current->next;
        }
    }
    Edge *edges = (Edge*)malloc(edgeCount*sizeof(Edge));
    int edgeIndex = 0;
    for(int i = 0; i < graph->cityCount; i++) {
        adjListNode current = graph->cities[i].head;
        while(current!=NULL) {
            if(i<current->dest){
                edges[edgeIndex].src = i;
                edges[edgeIndex].dest = current->dest;
                edges[edgeIndex].weight = current->weight;
                edgeIndex++;
            }
            current = current->next;
        }
    }
    for(int i=0;i<edgeCount-1;i++) {
        for(int j=0;j<edgeCount-i-1;j++) {
            if(compareEdges(&edges[j],&edges[j+1])>0) {
                Edge temp = edges[j];
                edges[j] = edges[j+1];
                edges[j+1] = temp;
            }
        }
    }
    UnionFind *uf = createUnionFind(graph->cityCount);
    printf("Resultant MST:\n");
    int mstWeight = 0;
    int edgesAdded = 0;
    for(int i=0;i<edgeCount&&edgesAdded<graph->cityCount-1;i++) {
        int srcParent = findParent(uf, edges[i].src);
        int destParent = findParent(uf, edges[i].dest);
        if(srcParent!=destParent) {
            printf("%s - %s : %d\n", graph->cities[edges[i].src].name, graph->cities[edges[i].dest].name, edges[i].weight);
            mstWeight += edges[i].weight;
            unionSets(uf, edges[i].src, edges[i].dest);
            edgesAdded++;
        }
    }
    printf("Total cost: %d\n", mstWeight);
    clock_t end = clock();
    double time_taken = ((double)(end-start)) / CLOCKS_PER_SEC * 1000;
    printf("Consumed time: %.3lf milliseconds\n", time_taken);
    *totalCost = mstWeight;
    *execTime = time_taken;
    free(edges);
    freeUnionFind(uf);
}
void compareAlgorithms(Graph *graph, char source[30]){
    int idex = findCity(graph, source);
    if (idex == -1) {
        printf("Source city not found!\n");
        return;
    }
    int primCost = 0, kruskalCost = 0;
    double primTime = 0.0, kruskalTime = 0.0;
    applyPrims(graph, source, &primCost, &primTime);
    applyKruskal(graph, &kruskalCost, &kruskalTime);
    printf("Prim's Cost: %d, Time: %.3lf ms\n", primCost, primTime);
    printf("Kruskal's Cost: %d, Time: %.3lf ms\n", kruskalCost, kruskalTime);
}
