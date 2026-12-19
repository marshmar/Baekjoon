#include<iostream>
#include<queue>
#include<stack>
#include<vector>
#include<cstring>
#include<algorithm>

using namespace std;
int N, M, V;
bool visited[1004];

vector<vector<int>> graph;

vector<int> DFS(int start)
{
	stack<int> s;
	vector<int> ret;

	s.push(start);
	
	while (s.size())
	{
		int cur = s.top();
		s.pop();
		if (visited[cur]) continue;
		visited[cur] = true;
		ret.push_back(cur);

		for (int i = graph[cur].size() - 1; i >= 0; i--)
		{
			if (!visited[graph[cur][i]])
				s.push(graph[cur][i]);
		}
	}
	return ret;
}

vector<int> BFS(int start)
{
	queue<int> q;
	vector<int> ret;

	visited[start] = true;
	q.push(start);

	while (q.size())
	{
		int cur = q.front();
		ret.push_back(cur);
		q.pop();

		for (auto i = 0; i < graph[cur].size(); i++)
		{
			if (visited[graph[cur][i]] == true) continue;
			q.push(graph[cur][i]);
			visited[graph[cur][i]] = true;
		}
	}

	return ret;
}

int main()
{
	ios_base::sync_with_stdio(false);
	cin.tie(NULL); 
	cout.tie(NULL);

	cin >> N >> M >> V;

	graph.resize(N+1);

	for (int i = 0; i < M; i++)
	{
		int v1, v2;
		cin >> v1 >> v2;

		graph[v1].push_back(v2);
		graph[v2].push_back(v1);
	}

	for (int i = 1; i <= N; i++)
	{
		sort(graph[i].begin(), graph[i].end());
	}

	vector<int> dfsRet = DFS(V);
	memset(visited, 0, 1004);
	vector<int> bfsRet = BFS(V);

	for (auto& e : dfsRet)
		cout << e << " ";
	cout << endl;
	for (auto& e : bfsRet)
		cout << e << " ";

}
