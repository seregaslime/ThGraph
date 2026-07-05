#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <stack>
#include <algorithm>
#include <climits>
#include <sstream>
#include <map>
#include <set>

using namespace std;

enum GraphType 
{
    UNDIRECTED,  // неориентированный
    DIRECTED     // ориентированный
};

class Graph
{
private:
    map<int, map<int, int> > adjacencyMap;  // словарь: вершина -> (сосед -> вес)
    set<int> vertices;  // множество всех вершин
    GraphType type;

public:
    // Конструктор по умолчанию
    Graph() : type(UNDIRECTED) {}
    
    // Конструктор из файла
    Graph(const string& filename, GraphType graphType) : type(graphType)
    {
        readGraph(filename);
    }

    // 1) size - возвращает количество вершин
    int size() const
    {
        return vertices.size();
    }

    // 2) weight - возвращает вес ребра/дуги
    int weight(int from, int to) const
    {
        if (vertices.count(from) && vertices.count(to))
        {
            auto it_from = adjacencyMap.find(from);
            if (it_from != adjacencyMap.end())
            {
                auto it_to = it_from->second.find(to);
                if (it_to != it_from->second.end())
                    return it_to->second;
            }
        }
        return 0;
    }

    // 3) is_edge - проверяет наличие ребра/дуги
    bool is_edge(int from, int to) const
    {
        if (vertices.count(from) && vertices.count(to))
        {
            auto it_from = adjacencyMap.find(from);
            if (it_from != adjacencyMap.end())
            {
                return it_from->second.count(to) > 0;
            }
        }
        return false;
    }

    // 4) add_vertex - добавляет вершину
    void add_vertex(int vertex)
    {
        if (vertex < 0) 
        {
            cout << "Ошибка: номер вершины не может быть отрицательным" << endl;
            return;
        }
        
        // Если вершина уже существует
        if (vertices.count(vertex)) 
        {
            cout << "Вершина " << vertex << " уже существует" << endl;
            return;
        }
        
        // Добавляем вершину
        vertices.insert(vertex);
        adjacencyMap[vertex] = map<int, int>();  // создаем пустую строку в матрице
        
        cout << "Вершина " << vertex << " успешно добавлена. Теперь граф имеет " << vertices.size() << " вершин" << endl;
    }

    // 5) add_edge - добавляет ребро
    void add_edge(int from, int to, int weight)
    {
        // Проверяем существование вершин
        if (!vertices.count(from)) 
        {
            cout << "Ошибка: вершина " << from << " не существует. ";
            cout << "Сначала добавьте вершину с помощью команды 3." << endl;
            return;
        }
        
        if (!vertices.count(to)) 
        {
            cout << "Ошибка: вершина " << to << " не существует. ";
            cout << "Сначала добавьте вершину с помощью команды 3." << endl;
            return;
        }
        
        if (from < 0 || to < 0) 
        {
            cout << "Ошибка: неверные номера вершин" << endl;
            return;
        }
        
        adjacencyMap[from][to] = weight;
        if (type == UNDIRECTED) 
        {
            adjacencyMap[to][from] = weight;
        }
        cout << "Ребро " << from << " - " << to << " с весом " << weight << " добавлено" << endl;
    }

    // 6) list_of_edges - возвращает список рёбер
    vector<vector<int> > list_of_edges() const
    {
        vector<vector<int> > edges;
        for (auto it_from = adjacencyMap.begin(); it_from != adjacencyMap.end(); ++it_from)
        {
            int from = it_from->first;
            for (auto it_to = it_from->second.begin(); it_to != it_from->second.end(); ++it_to)
            {
                int to = it_to->first;
                int weight = it_to->second;
                
                if (type == DIRECTED || (type == UNDIRECTED && from <= to))
                {
                    vector<int> edge;
                    edge.push_back(from);
                    edge.push_back(to);
                    edge.push_back(weight);
                    edges.push_back(edge);
                }
            }
        }
        return edges;
    }

    // Перегруженная версия с аргументом (вершина)
    vector<vector<int> > list_of_edges(int vertex) const
    {
        vector<vector<int> > edges;
        if (vertices.count(vertex))
        {
            auto it = adjacencyMap.find(vertex);
            if (it != adjacencyMap.end())
            {
                for (auto it_neighbor = it->second.begin(); it_neighbor != it->second.end(); ++it_neighbor)
                {
                    vector<int> edge;
                    edge.push_back(vertex);
                    edge.push_back(it_neighbor->first);
                    edge.push_back(it_neighbor->second);
                    edges.push_back(edge);
                }
            }
        }
        return edges;
    }

    // Создание пустого графа
    void createEmptyGraph(int n, GraphType graphType = UNDIRECTED)
    {
        adjacencyMap.clear();
        vertices.clear();
        type = graphType;
        
        // Создаем n вершин с номерами от 0 до n-1
        for (int i = 0; i < n; i++)
        {
            add_vertex(i);
        }
    }

    // Чтение графа из файла
    void readGraph(const string& filename)
    {
        ifstream file(filename.c_str());
        if (!file.is_open())
        {
            cout << "Ошибка: не удалось открыть файл " << filename << endl;
            return;
        }

        string typeGraph;
        getline(file, typeGraph);
        if (typeGraph == "directed") 
        {
            type = DIRECTED;
        } 
        else 
        {
            type = UNDIRECTED;
        }

        adjacencyMap.clear();
        vertices.clear();
        
        int from, to, weight;
        while (file >> from >> to >> weight)
        {
            // Добавляем вершины, если их еще нет
            if (!vertices.count(from)) 
            {
                vertices.insert(from);
                adjacencyMap[from] = map<int, int>();
            }
            if (!vertices.count(to)) 
            {
                vertices.insert(to);
                adjacencyMap[to] = map<int, int>();
            }
            
            // Добавляем ребро
            adjacencyMap[from][to] = weight;
            if (type == UNDIRECTED)
            {
                adjacencyMap[to][from] = weight;
            }
        }
        file.close();
    }

    // Удаление вершины
    void remove_vertex(int vertex)
    {
        if (!vertices.count(vertex)) return;
        
        // Удаляем вершину из множества
        vertices.erase(vertex);
        
        // Удаляем все ребра, инцидентные этой вершине
        adjacencyMap.erase(vertex);
        
        // Удаляем все ссылки на эту вершину из других вершин
        for (auto it = adjacencyMap.begin(); it != adjacencyMap.end(); ++it)
        {
            it->second.erase(vertex);
        }
    }

    // Удаление ребра
    void remove_edge(int from, int to)
    {
        if (vertices.count(from) && vertices.count(to))
        {
            auto it = adjacencyMap.find(from);
            if (it != adjacencyMap.end())
            {
                it->second.erase(to);
            }
            
            if (type == UNDIRECTED)
            {
                it = adjacencyMap.find(to);
                if (it != adjacencyMap.end())
                {
                    it->second.erase(from);
                }
            }
        }
    }

    // Вывод списка вершин
    vector<int> get_vertices() const
    {
        vector<int> verts;
        for (auto it = vertices.begin(); it != vertices.end(); ++it)
        {
            verts.push_back(*it);
        }
        return verts;
    }

    // Получить отсортированный список вершин
    vector<int> get_sorted_vertices() const
    {
        vector<int> verts;
        for (auto it = vertices.begin(); it != vertices.end(); ++it)
        {
            verts.push_back(*it);
        }
        sort(verts.begin(), verts.end());
        return verts;
    }

    // Получить матрицу смежности
    vector<vector<int> > get_adjacency_matrix() const
    {
        vector<int> sorted_vertices = get_sorted_vertices();
        int n = sorted_vertices.size();
        
        // Создаем матрицу n x n, заполненную нулями
        vector<vector<int> > matrix(n, vector<int>(n, 0));
        
        // Заполняем матрицу
        for (int i = 0; i < n; i++)
        {
            int from = sorted_vertices[i];
            auto it_from = adjacencyMap.find(from);
            if (it_from != adjacencyMap.end())
            {
                for (int j = 0; j < n; j++)
                {
                    int to = sorted_vertices[j];
                    auto it_to = it_from->second.find(to);
                    if (it_to != it_from->second.end())
                    {
                        matrix[i][j] = it_to->second;
                    }
                }
            }
        }
        
        return matrix;
    }

    // Проверка связности (для неориентированного графа)
    bool is_connected()
    {
        if (type == DIRECTED) 
        {
            cout << "Для ориентированного графа используйте компоненты слабой связности" << endl;
            return false;
        }
        
        if (vertices.empty()) return true;
        
        set<int> visited;
        int start = *vertices.begin();  // берем первую вершину
        DFS(start, visited);
        
        return visited.size() == vertices.size();
    }

    // Компоненты связности (для неориентированного графа)
    vector<vector<int> > connected_components()
    {
        vector<vector<int> > components;
        set<int> visited;
        
        for (auto it = vertices.begin(); it != vertices.end(); ++it)
        {
            if (!visited.count(*it))
            {
                vector<int> component;
                DFS(*it, visited, component);
                components.push_back(component);
            }
        }
        return components;
    }

    // Компоненты слабой связности (для ориентированного графа)
    vector<vector<int> > weakly_connected_components()
    {
        // Для слабой связности игнорируем направление рёбер
        // Создаем временный неориентированный граф
        map<int, set<int> > tempAdjacency;
        
        // Копируем все рёбра без учёта направления
        for (auto it_from = adjacencyMap.begin(); it_from != adjacencyMap.end(); ++it_from)
        {
            int from = it_from->first;
            for (auto it_to = it_from->second.begin(); it_to != it_from->second.end(); ++it_to)
            {
                int to = it_to->first;
                tempAdjacency[from].insert(to);
                tempAdjacency[to].insert(from);
            }
        }
        
        // Находим компоненты связности во временном графе
        vector<vector<int> > components;
        set<int> visited;
        
        for (auto it = vertices.begin(); it != vertices.end(); ++it)
        {
            if (!visited.count(*it))
            {
                vector<int> component;
                DFS_weak(*it, visited, component, tempAdjacency);
                components.push_back(component);
            }
        }
        return components;
    }

    // Поиск кратчайшего пути (алгоритм Дейкстры)
    pair<vector<int>, int> shortest_path(int start, int end)
    {
        if (!vertices.count(start) || !vertices.count(end))
        {
            return make_pair(vector<int>(), -1);
        }
        
        map<int, int> dist;
        map<int, int> prev;
        set<int> unvisited = vertices;
        
        // Инициализация
        for (auto it = vertices.begin(); it != vertices.end(); ++it)
        {
            dist[*it] = INT_MAX;
            prev[*it] = -1;
        }
        dist[start] = 0;
        
        while (!unvisited.empty())
        {
            // Находим вершину с минимальным расстоянием
            int u = -1;
            int minDist = INT_MAX;
            for (auto it = unvisited.begin(); it != unvisited.end(); ++it)
            {
                if (dist[*it] < minDist)
                {
                    minDist = dist[*it];
                    u = *it;
                }
            }
            
            if (u == -1 || dist[u] == INT_MAX) break;
            unvisited.erase(u);
            
            // Если достигли конечной вершины, можно выйти
            if (u == end) break;
            
            // Обновляем расстояния до соседей
            auto it_u = adjacencyMap.find(u);
            if (it_u != adjacencyMap.end())
            {
                for (auto it_neighbor = it_u->second.begin(); it_neighbor != it_u->second.end(); ++it_neighbor)
                {
                    int v = it_neighbor->first;
                    int weight = it_neighbor->second;
                    
                    // Проверяем, что сосед еще не посещен и есть более короткий путь
                    if (unvisited.count(v) && dist[u] != INT_MAX) 
                    {
                        int newDist = dist[u] + weight;
                        if (newDist < dist[v])
                        {
                            dist[v] = newDist;
                            prev[v] = u;
                        }
                    }
                }
            }
        }
        
        // Восстанавливаем путь
        vector<int> path;
        if (dist[end] == INT_MAX)
            return make_pair(path, -1);
            
        for (int v = end; v != -1; v = prev[v])
            path.push_back(v);
        reverse(path.begin(), path.end());
        
        return make_pair(path, dist[end]);
    }

    // Расстояния от вершины до всех остальных
    map<int, int> distances_from_vertex(int start)
    {
        map<int, int> dist;
        if (!vertices.count(start))
        {
            return dist;
        }
        
        set<int> unvisited = vertices;
        
        // Инициализация
        for (auto it = vertices.begin(); it != vertices.end(); ++it)
        {
            dist[*it] = INT_MAX;
        }
        dist[start] = 0;
        
        while (!unvisited.empty())
        {
            // Находим вершину с минимальным расстоянием
            int u = -1;
            int minDist = INT_MAX;
            for (auto it = unvisited.begin(); it != unvisited.end(); ++it)
            {
                if (dist[*it] < minDist)
                {
                    minDist = dist[*it];
                    u = *it;
                }
            }
            
            if (u == -1 || dist[u] == INT_MAX) break;
            unvisited.erase(u);
            
            // Обновляем расстояния до соседей
            auto it_u = adjacencyMap.find(u);
            if (it_u != adjacencyMap.end())
            {
                for (auto it_neighbor = it_u->second.begin(); it_neighbor != it_u->second.end(); ++it_neighbor)
                {
                    int v = it_neighbor->first;
                    int weight = it_neighbor->second;
                    
                    if (unvisited.count(v) && dist[u] != INT_MAX) 
                    {
                        int newDist = dist[u] + weight;
                        if (newDist < dist[v])
                        {
                            dist[v] = newDist;
                        }
                    }
                }
            }
        }
        
        return dist;
    }

    // Минимальное остовное дерево (алгоритм Прима) - ТОЛЬКО ДЛЯ НЕОРИЕНТИРОВАННЫХ
    Graph minimum_spanning_tree()
    {
        Graph mst;
        mst.type = UNDIRECTED;
        
        if (vertices.empty() || type == DIRECTED) 
        {
            cout << "Минимальное остовное дерево работает только для неориентированных графов" << endl;
            return mst;
        }
        
        set<int> inMST;
        map<int, int> key;
        map<int, int> parent;
        
        // Инициализация
        for (auto it = vertices.begin(); it != vertices.end(); ++it)
        {
            key[*it] = INT_MAX;
            parent[*it] = -1;
            mst.add_vertex(*it);  // добавляем все вершины в MST
        }
        
        int start = *vertices.begin();
        key[start] = 0;
        
        for (int count = 0; count < vertices.size(); count++)
        {
            // Находим вершину с минимальным ключом
            int u = -1;
            int minKey = INT_MAX;
            for (auto it = vertices.begin(); it != vertices.end(); ++it)
            {
                if (!inMST.count(*it) && key[*it] < minKey)
                {
                    minKey = key[*it];
                    u = *it;
                }
            }
            
            if (u == -1) break;
            inMST.insert(u);
            
            // Добавляем ребро в MST, если есть родитель
            if (parent[u] != -1)
            {
                int weight = adjacencyMap[parent[u]][u];
                mst.add_edge(parent[u], u, weight);
            }
            
            // Обновляем ключи соседей
            auto it_u = adjacencyMap.find(u);
            if (it_u != adjacencyMap.end())
            {
                for (auto it_neighbor = it_u->second.begin(); it_neighbor != it_u->second.end(); ++it_neighbor)
                {
                    int v = it_neighbor->first;
                    int weight = it_neighbor->second;
                    
                    if (!inMST.count(v) && weight < key[v])
                    {
                        parent[v] = u;
                        key[v] = weight;
                    }
                }
            }
        }
        
        return mst;
    }

    // Вывод графа в виде матрицы смежности
    void printGraph() const
    {
        vector<int> sorted_vertices = get_sorted_vertices();
        int n = sorted_vertices.size();
        
        cout << "Матрица смежности (" << n << " вершин):" << endl;
        
        // Выводим заголовок с номерами вершин
        cout << "    ";
        for (int i = 0; i < n; i++)
        {
            cout << sorted_vertices[i] << " ";
        }
        cout << endl;
        
        // Выводим матрицу
        vector<vector<int> > matrix = get_adjacency_matrix();
        for (int i = 0; i < n; i++)
        {
            cout << sorted_vertices[i] << ": ";
            for (int j = 0; j < n; j++)
            {
                cout << matrix[i][j] << " ";
            }
            cout << endl;
        }
    }

    // Вывод графа в виде списка смежности
    void printGraphAsList() const
    {
        cout << "Список смежности (" << vertices.size() << " вершин):" << endl;
        
        // Выводим заголовок с номерами вершин
        cout << "Вершины: ";
        for (auto it = vertices.begin(); it != vertices.end(); ++it)
        {
            cout << *it << " ";
        }
        cout << endl << endl;
        
        // Выводим список смежности
        for (auto it_from = adjacencyMap.begin(); it_from != adjacencyMap.end(); ++it_from)
        {
            cout << it_from->first << ": ";
            for (auto it_to = it_from->second.begin(); it_to != it_from->second.end(); ++it_to)
            {
                cout << "(" << it_to->first << ", " << it_to->second << ") ";
            }
            cout << endl;
        }
    }

private:
    // Вспомогательная функция DFS
    void DFS(int v, set<int>& visited)
    {
        visited.insert(v);
        auto it = adjacencyMap.find(v);
        if (it != adjacencyMap.end())
        {
            for (auto it_neighbor = it->second.begin(); it_neighbor != it->second.end(); ++it_neighbor)
            {
                if (!visited.count(it_neighbor->first))
                    DFS(it_neighbor->first, visited);
            }
        }
    }
    
    void DFS(int v, set<int>& visited, vector<int>& component)
    {
        visited.insert(v);
        component.push_back(v);
        auto it = adjacencyMap.find(v);
        if (it != adjacencyMap.end())
        {
            for (auto it_neighbor = it->second.begin(); it_neighbor != it->second.end(); ++it_neighbor)
            {
                if (!visited.count(it_neighbor->first))
                    DFS(it_neighbor->first, visited, component);
            }
        }
    }
    
    void DFS_weak(int v, set<int>& visited, vector<int>& component, const map<int, set<int> >& tempAdjacency)
    {
        visited.insert(v);
        component.push_back(v);
        auto it = tempAdjacency.find(v);
        if (it != tempAdjacency.end())
        {
            for (auto it_neighbor = it->second.begin(); it_neighbor != it->second.end(); ++it_neighbor)
            {
                if (!visited.count(*it_neighbor))
                    DFS_weak(*it_neighbor, visited, component, tempAdjacency);
            }
        }
    }
};

void showMenu()
{
    cout << "--------Главное меню---------" << endl;
    cout << "1. Создать пустой граф." << endl;
    cout << "2. Считать граф из файла." << endl;
    cout << "3. Добавить вершину к графу." << endl;
    cout << "4. Добавить ребро к графу." << endl;
    cout << "5. Удалить вершину у графа." << endl;
    cout << "6. Удалить ребро у графа." << endl;
    cout << "7. Вывести список всех вершин у графа." << endl;
    cout << "8. Вывести список всех ребер у графа." << endl;
    cout << "9. Проверить связность графа." << endl;
    cout << "10. Вывести компоненты связности графа." << endl;
    cout << "11. Вывести компоненты слабой связности орграфа." << endl;
    cout << "12. Найти кратчайший путь и его длину между двумя заданными вершинами." << endl;
    cout << "13. Найти расстояния от вершины до всех остальных вершин." << endl;
    cout << "14. Вывести минимальное остовное дерево для графа." << endl;
    cout << "15. Вывести граф (матрица смежности)." << endl;
    cout << "16. Вывести граф (список смежности)." << endl;
    cout << "17. Выход." << endl;
}

int main()
{
    Graph graph;
    int choice;
    
    do 
    {
        showMenu();
        cout << "Введите номер функции: ";
        cin >> choice;
        
        switch(choice) 
        {
            case 1:
            {
                int n;
                string typeStr;
                GraphType graphType;
                
                cout << "Введите количество вершин: ";
                cin >> n;
                cout << "Тип графа (directed/undirected): ";
                cin >> typeStr;
                
                graphType = (typeStr == "directed") ? DIRECTED : UNDIRECTED;
                graph.createEmptyGraph(n, graphType);
                cout << "Создан пустой граф с " << n << " вершинами" << endl;
                break;
            }
            
            case 2:
            {
                string path;
                string typeStr;
                GraphType graphType;
                
                cout << "Тип графа (directed/undirected): ";
                cin >> typeStr;
                cout << "Введите путь к файлу: ";
                cin >> path;
                
                graphType = (typeStr == "directed") ? DIRECTED : UNDIRECTED;
                graph = Graph(path, graphType);
                cout << "Граф загружен из файла" << endl;
                break;
            }
            
            case 3:
            {
                int vertex;
                cout << "Введите номер вершины: ";
                cin >> vertex;
                graph.add_vertex(vertex);
                break;
            }
            
            case 4:
            {
                int from, to, weight;
                cout << "Введите начальную вершину: ";
                cin >> from;
                cout << "Введите конечную вершину: ";
                cin >> to;
                cout << "Введите вес ребра: ";
                cin >> weight;
                graph.add_edge(from, to, weight);
                break;
            }
            
            case 5:
            {
                int vertex;
                cout << "Введите номер вершины для удаления: ";
                cin >> vertex;
                graph.remove_vertex(vertex);
                cout << "Вершина удалена" << endl;
                break;
            }
            
            case 6:
            {
                int from, to;
                cout << "Введите начальную вершину: ";
                cin >> from;
                cout << "Введите конечную вершину: ";
                cin >> to;
                graph.remove_edge(from, to);
                cout << "Ребро удалено" << endl;
                break;
            }
            
            case 7:
            {
                vector<int> vertices = graph.get_vertices();
                cout << "Вершины графа: ";
                for (int i = 0; i < vertices.size(); i++)
                    cout << vertices[i] << " ";
                cout << endl;
                break;
            }
            
            case 8:
            {
                vector<vector<int> > edges = graph.list_of_edges();
                cout << "Рёбра графа:" << endl;
                for (int i = 0; i < edges.size(); i++)
                    cout << edges[i][0] << " - " << edges[i][1] << " (вес: " << edges[i][2] << ")" << endl;
                break;
            }
            
            case 9:
            {
                if (graph.is_connected())
                    cout << "Граф связный" << endl;
                else
                    cout << "Граф не связный" << endl;
                break;
            }
            
            case 10:
            {
                vector<vector<int> > components = graph.connected_components();
                cout << "Компоненты связности:" << endl;
                for (int i = 0; i < components.size(); i++)
                {
                    cout << "Компонента " << i + 1 << ": ";
                    for (int j = 0; j < components[i].size(); j++)
                        cout << components[i][j] << " ";
                    cout << endl;
                }
                break;
            }
            
            case 11:
            {
                vector<vector<int> > components = graph.weakly_connected_components();
                cout << "Компоненты слабой связности:" << endl;
                for (int i = 0; i < components.size(); i++)
                {
                    cout << "Компонента " << i + 1 << ": ";
                    for (int j = 0; j < components[i].size(); j++)
                        cout << components[i][j] << " ";
                    cout << endl;
                }
                break;
            }
            
            case 12:
            {
                int start, end;
                cout << "Введите начальную вершину: ";
                cin >> start;
                cout << "Введите конечную вершину: ";
                cin >> end;
                
                pair<vector<int>, int> result = graph.shortest_path(start, end);
                if (result.second == -1)
                {
                    cout << "Путь не существует" << endl;
                }
                else
                {
                    cout << "Кратчайший путь: ";
                    for (int i = 0; i < result.first.size(); i++)
                    {
                        cout << result.first[i];
                        if (i != result.first.size() - 1)
                            cout << " -> ";
                    }
                    cout << endl << "Длина пути: " << result.second << endl;
                }
                break;
            }
            
            case 13:
            {
                int start;
                cout << "Введите начальную вершину: ";
                cin >> start;
                
                map<int, int> distances = graph.distances_from_vertex(start);
                cout << "Расстояния от вершины " << start << ":" << endl;
                for (auto it = distances.begin(); it != distances.end(); ++it)
                {
                    if (it->second == INT_MAX)
                        cout << "до " << it->first << ": недостижима" << endl;
                    else
                        cout << "до " << it->first << ": " << it->second << endl;
                }
                break;
            }
            
            case 14:
            {
                Graph mst = graph.minimum_spanning_tree();
                cout << "Минимальное остовное дерево:" << endl;
                mst.printGraph();
                break;
            }
            
            case 15:
            {
                graph.printGraph();
                break;
            }
            
            case 16:
            {
                graph.printGraphAsList();
                break;
            }
            
            case 17:
            {
                cout << "До свидания!" << endl;
                break;
            }
            
            default:
                cout << "Неверный выбор!" << endl;
        }
        cout << endl;
    } 
    while(choice != 17);

    return 0;
}