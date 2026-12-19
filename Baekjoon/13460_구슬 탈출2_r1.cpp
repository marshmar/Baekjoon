#include<iostream>
#include<queue>

using namespace std;

struct State
{
	int ry;
	int rx;
	int by;
	int bx;
	int count;
};

char board[10][11];
bool visited[10][10][10][10];

int dy[4]{-1, 0, 1, 0};
int dx[4]{0, 1, 0, -1};

int roll(int& y, int& x, int dy, int dx)
{
	int dist = 0;
	while (board[y + dy][x + dx] != '#' && board[y][x] != 'O')
	{
		y += dy;
		x += dx;
		dist++;
	}
	return dist;
}

int bfs(int sry, int srx, int sby, int sbx)
{
	queue<State> q;
	q.push({ sry, srx, sby, sbx, 0 });
	visited[sry][srx][sby][sbx] = true;

	while (q.size())
	{
		State s = q.front();
		q.pop();

		if (s.count >= 10) continue;


		for (int i = 0; i < 4; i++)
		{
			int ry = s.ry, rx = s.rx, by = s.by, bx = s.bx;

			int dr = roll(ry, rx, dy[i], dx[i]);
			int db = roll(by, bx, dy[i], dx[i]);
			
			if (board[by][bx] == 'O') continue;
			if (board[ry][rx] == 'O') return s.count + 1;
			
			if (ry == by && rx == bx)
			{
				if (dr > db)
				{
					ry -= dy[i];
					rx -= dx[i];
				}
				else
				{
					by -= dy[i];
					bx -= dx[i];
				}
			}

			if (!visited[ry][rx][by][bx])
			{
				visited[ry][rx][by][bx] = true;
				q.push({ ry, rx, by, bx, s.count + 1 });
			}
		}
	}

	return -1;
}

int main()
{
	int N, M;
	cin >> N >> M;

	int sry = 0, srx = 0, sby = 0, sbx = 0;

	for (int i = 0; i < N; i++)
	{
		for (int j = 0; j < M; j++)
		{
			cin >> board[i][j];
			if (board[i][j] == 'R')
			{
				sry = i;
				srx = j;
				board[i][j] = '.';
			}
			else if (board[i][j] == 'B')
			{
				sby = i;
				sbx = j;
				board[i][j] = '.';
			}
		}
	}

	cout << bfs(sry, srx, sby, sbx) << endl;
	return 0;
}