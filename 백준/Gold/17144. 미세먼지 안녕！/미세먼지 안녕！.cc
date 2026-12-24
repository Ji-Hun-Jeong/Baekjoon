#include <iostream>
#include <vector>
#include <queue>
#include <stack>
#include <algorithm>
#include <set>
#include <string>
#include <climits>
#include <array>
#include <cmath>
#include <cstring>

enum { Max = 50 };
int N = 0;
int M = 0;
int T = 0;
int Dust[Max][Max] = { 0 };
std::vector<std::pair<int, int>> StartPos;
std::pair<int, int> Dir0[3] =
{
	 { -1, 0 },{ 0, 1 },{ 1, 0 }
};

std::pair<int, int> Dir1[3] =
{
	 { 1, 0 },{ 0, 1 },{ -1, 0 }
};

int DirY[4] = { -1,0,1,0 };
int DirX[4] = { 0,1,0,-1 };
bool IsValid(int InY, int InX)
{
	return 0 <= InY && InY < N && 0 <= InX && InX < M && Dust[InY][InX] != -1;
}

void Diffuse()
{
	int Temp[Max][Max] = { 0 };
	Temp[StartPos[0].first][StartPos[0].second] = -1;
	Temp[StartPos[1].first][StartPos[1].second] = -1;

	for (int i = 0; i < N; ++i)
	{
		for (int j = 0; j < M; ++j)
		{
			int SpaceDust = Dust[i][j];
			if (SpaceDust <= 0)
				continue;
			int Value = SpaceDust / 5.0f;
			for (int k = 0; k < 4; ++k)
			{
				int NY = i + DirY[k];
				int NX = j + DirX[k];

				if (IsValid(NY, NX) == false)
					continue;

				Temp[NY][NX] += Value;
				SpaceDust -= Value;
			}
			Temp[i][j] += SpaceDust;
		}
	}

	std::memcpy(Dust, Temp, sizeof(Dust));
}

void Move(int InStartY, int InStartX, int InType)
{
	std::pair <int, int>* Dirs = InType == 0 ? Dir0 : Dir1;
	int Y = InStartY;
	int X = InStartX;
	int DirNum = 0;

	while (true)
	{
		int NextY = Y + Dirs[DirNum].first;
		int NextX = X + Dirs[DirNum].second;

		if (IsValid(NextY, NextX) == false)
		{
			DirNum += 1;
			NextY = Y + Dirs[DirNum].first;
			NextX = X + Dirs[DirNum].second;
		}

		Dust[Y][X] = Dust[NextY][NextX];

		if (Y == InStartY && DirNum == 2)
		{
			Y = NextY;
			break;
		}

		Y = NextY;
		X = NextX;
	}

	for (int i = X; i > 1; --i)
		Dust[Y][i] = Dust[Y][i - 1];
	Dust[Y][1] = 0;
}
int main()
{
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);
	std::cout.tie(nullptr);

	std::cin >> N >> M >> T;
	for (int i = 0; i < N; ++i)
		for (int j = 0; j < M; ++j)
		{
			std::cin >> Dust[i][j];
			if (Dust[i][j] == -1)
				StartPos.emplace_back(i, j);
		}

	while (T--)
	{
		Diffuse();

		Move(StartPos[0].first - 1, StartPos[0].second, 0);
		Move(StartPos[1].first + 1, StartPos[1].second, 1);
	}

	int Sum = 0;
	for (int i = 0; i < N; ++i)
		for (int j = 0; j < M; ++j)
		{
			if (Dust[i][j] > 0)
				Sum += Dust[i][j];
		}
	std::cout << Sum;
}