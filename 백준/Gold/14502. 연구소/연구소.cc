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

int N = 0;
int M = 0;
int Map[8][8] = { 0 };
int DirY[4] = { -1, 0, 1, 0 };
int DirX[4] = { 0, 1, 0, -1 };
std::vector<std::pair<int, int>> Biruses;

int Search(int InStart, int InCount)
{
	if (InCount == 0)
	{
		// 모든 바이러스를 이용해 연구소를 감염시킨다. 그리고 안전구역 개수를 리턴한다.
		int NewMap[8][8];
		std::memcpy(NewMap, Map, sizeof(Map));

		std::queue<std::pair<int, int>> Q;
		for (const auto& Birus : Biruses)
			Q.emplace(Birus);

		while (Q.empty() == false)
		{
			auto YX = Q.front();
			Q.pop();

			int Y = YX.first;
			int X = YX.second;

			for (int i = 0; i < 4; ++i)
			{
				int NY = Y + DirY[i];
				int NX = X + DirX[i];

				if (0 <= NY && NY < N && 0 <= NX && NX < M)
				{
					if (NewMap[NY][NX] == 0)
					{
						NewMap[NY][NX] = 2;
						Q.emplace(NY, NX);
					}
				}
			}
		}

		int Sum = 0;
		for (int i = 0; i < N; ++i)
		{
			for (int j = 0; j < M; ++j)
			{
				if (NewMap[i][j] == 0)
					Sum += 1;
			}
		}

		return Sum;
	}

	int Max = 0;
	for (int i = InStart; i < N * M; ++i)
	{
		int Y = i / M;
		int X = i % M;

		if (Map[Y][X] == 0)
		{
			Map[Y][X] = 1;

			Max = std::max(Max, Search(i + 1, InCount - 1));

			Map[Y][X] = 0;
		}
	}
	return Max;
}
int main()
{
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);
	std::cout.tie(nullptr);

	std::cin >> N >> M;
	for (int i = 0; i < N; ++i)
	{
		for (int j = 0; j < M; ++j)
		{
			std::cin >> Map[i][j];
			if (Map[i][j] == 2)
				Biruses.emplace_back(i, j);
		}
	}

	int Max = Search(0, 3);
	std::cout << Max;
}