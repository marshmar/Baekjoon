#include<iostream>
#include<queue>
#include<tuple>
using namespace std;

int N, M;
char map[104][104];

int dx[4]{ -1, 0, 1, 0 };
int dy[4]{ 0, 1, 0, -1 };

int visited[104][104];

void bfs(int startY, int startX)
{
	queue<pair<int, int>> q;
	q.push({ startY, startX });

	visited[startY][startX] = 1;

	while (q.size())
	{
		int cy = q.front().first, cx = q.front().second;
		q.pop();

		for (int i = 0; i < 4; i++)
		{
			int ny = cy + dy[i];
			int nx = cx + dx[i];

			if (ny < 0 || ny >= N || nx < 0 || nx >= M) continue;
			if (map[ny][nx] == '0' || visited[ny][nx]) continue;
			q.push({ ny, nx });
			visited[ny][nx] = visited[cy][cx] + 1;
		}
	}
}

int main()
{
	ios_base::sync_with_stdio(false);
	cin.tie(NULL); cout.tie(NULL);

	cin >> N >> M;

	for (int i = 0; i < N; i++)
	{
		string s;
		cin >> s;

		for (int j = 0; j < s.length(); j++)
		{
			map[i][j] = s[j];
		}
	}

	bfs(0, 0);
	cout << visited[N-1][M-1] << endl;

	return 0;
}