#include <iostream>
#include <vector>
#include <queue>
#include <stack>
#include <algorithm>
#include <set>
#include <string>
#include <climits>
#include <array>

int N, M;
int City[50][50] = { 0 };
int Selected[50][50] = { 0 };

int GetDistance(int InY, int InX)
{
	int Min = INT_MAX;
	for (int i = 0; i < N; ++i)
	{
		for (int j = 0; j < N; ++j)
		{
			if (Selected[i][j] == 0)
				continue;
			int Distance = std::abs(InY - i) + std::abs(InX - j);
			Min = std::min(Min, Distance);
		}
	}
	return Min;
}

int GetMinDistance(int InCount, int InStart)
{
	if (InCount == 0)
	{
		int Sum = 0;
		for (int i = 0; i < N; ++i)
		{
			for (int j = 0; j < N; ++j)
			{
				if (City[i][j] != 1)
					continue;
				Sum += GetDistance(i, j);
			}
		}
		return Sum;
	}

	int Min = INT_MAX;
	for (int i = InStart; i < N * N; ++i)
	{
		int Y = i / N;
		int X = i % N;

		if (City[Y][X] != 2)
			continue;

		Selected[Y][X] = 1;

		Min = std::min(Min, GetMinDistance(InCount - 1, i + 1));

		Selected[Y][X] = 0;
	}

	return Min;
}
int main()
{
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);
	std::cout.tie(nullptr);

	std::cin >> N >> M;
	for (int i = 0; i < N; ++i)
		for (int j = 0; j < N; ++j)
			std::cin >> City[i][j];

	std::cout << GetMinDistance(M, 0);
}