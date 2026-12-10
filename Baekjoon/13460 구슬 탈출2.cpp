// 게임 목표: 빨간 구슬을 구멍을 통해서 빼내는 것, 파란 구슬이 구멍에 들어가면 안됨
// 빨간 구슬과 파란 구슬이 동시에 구멍에 빠져도 실패
// 최소 몇 번 만?, 10번 이하로 움직여서 뺴낼 수 없으면 -1 출력

#include<iostream>
#include<queue>

using namespace std;
using p_t = std::pair<int, int>;

struct State { int ry, rx, by, bx, cnt; };

int N, M; // N 보드의 세로 크기, M: 보드의 가로 크기
char board[10][11];
bool visited[10][10][10][10];
int dy[4] = { -1, 1, 0, 0 };
int dx[4] = { 0, 0, -1, 1 };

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
		State cur = q.front();
		q.pop();

		if (cur.cnt >= 10) continue;

		for (int d = 0; d < 4; d++)
		{
			int ry = cur.ry, rx = cur.rx, by = cur.by, bx = cur.bx;
			int rd = roll(ry, rx, dy[d], dx[d]);
			int bd = roll(by, bx, dy[d], dx[d]);

			if (board[by][bx] == 'O') continue;				// 파란 구슬이 빠지면 실패
			if (board[ry][rx] == 'O') return cur.cnt + 1;	// 빨간 구슬만 빠지면 정답

			if (ry == by && rx == bx) // 빨간 구슬과 파란 구슬이 겹치면 더 많이 간 쪽을 한 칸 뒤로
			{
				if (rd > bd)
				{
					ry -= dy[d];
					rx -= dx[d];
				}
				else
				{
					by -= dy[d];
					bx -= dx[d];
				}
			}

			if (!visited[ry][rx][by][bx])
			{
				visited[ry][rx][by][bx] = true;
				q.push({ ry, rx, by, bx, cur.cnt + 1 });
			}
		}
	}
	return -1;
}



int main()
{
	cin >> N >> M;

	int sry = 0, srx = 0, sby = 0, sbx = 0;
	for (int i = 0; i < N; i++)
	{
		for (int j = 0; j < M; j++)
		{
			cin >> board[i][j];
			if (board[i][j] == 'R')
			{
				sry = i; srx = j;
				board[i][j] = '.';
			}
			else if(board[i][j] == 'B')
			{
				sby = i; sbx = j;
				board[i][j] = '.';
 			}
		}
	}

	cout << bfs(sry, srx, sby, sbx);

	return 0;
}