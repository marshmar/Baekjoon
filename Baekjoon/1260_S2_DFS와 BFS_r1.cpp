#include<iostream>
#include<stack>
#include<queue>
#include<algorithm>
#include<vector>
using namespace std;

int N, M, V;

vector<vector<int>> graph;

vector<int> dfs(int start)
{
	vector<int> ret;
	bool visited[1004]{};
	
	stack<int> s;
	s.push(start);

	while (s.size())
	{
		int cur = s.top();
		s.pop();

		if (visited[cur]) continue;
		visited[cur] = true;
		ret.push_back(cur);

		for (int i = graph[cur].size()-1; i >= 0; i--)
		{
			if (!visited[graph[cur][i]])
			{
				s.push(graph[cur][i]);
			}
		}
	}

	return ret;
}

vector<int> bfs(int start)
{
	vector<int> ret;
	bool visited[1004]{};

	queue<int> q;
	q.push(start);
	visited[start] = true;

	while (q.size())
	{
		int cur = q.front();
		q.pop();
		ret.push_back(cur);

		for (int i = 0; i < graph[cur].size(); i++)
		{
			if (visited[graph[cur][i]]) continue;
			visited[graph[cur][i]] = true;
			q.push(graph[cur][i]);
		}
	}

	return ret;
}

int main()
{
	cin >> N >> M >> V;

	graph.resize(N + 4);
	for (int i = 0; i < M; i++)
	{
		int v1, v2;
		cin >> v1 >> v2;

		graph[v1].push_back(v2);
		graph[v2].push_back(v1);
	}

	for (auto& v : graph)
	{
		sort(v.begin(), v.end());
	}

	vector<int> retDfs = dfs(V);
	for (auto& e : retDfs)
		cout << e << " ";
	cout << "\n";

	vector<int> retBfs = bfs(V);
	for (auto& e : retBfs)
		cout << e << " ";
	cout << "\n";

	return 0;
}