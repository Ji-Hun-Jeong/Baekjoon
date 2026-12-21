#include <iostream>
#include <vector>
#include <queue>
#include <stack>
#include <algorithm>
#include <set>
#include <string>
#include <climits>
#include <array>

std::array<int, 8> DirX = { -1, -1, 0, 1, 1, 1, 0, -1 };
std::array<int, 8> DirY = { 0, -1, -1, -1, 0, 1, 1, 1 };

int N, M;
int Waters[50][50] = { 0 };
int Mark[50][50] = { 0 };

int main()
{
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);
	std::cout.tie(nullptr);

	std::cin >> N >> M;
	for (int i = 0; i < N; ++i)
		for (int j = 0; j < N; ++j)
			std::cin >> Waters[i][j];

	// y, x
	std::vector<std::pair<int, int>> Clouds;
	Clouds.emplace_back(N - 1, 0);
	Clouds.emplace_back(N - 1, 1);
	Clouds.emplace_back(N - 2, 0);
	Clouds.emplace_back(N - 2, 1);
	while (M--)
	{
		int Dir, Distance;
		std::cin >> Dir >> Distance;
		Dir -= 1;

		// Move
		Distance %= N;
		for (auto& Cloud : Clouds)
		{
			Cloud.first += DirY[Dir] * Distance;
			Cloud.second += DirX[Dir] * Distance;
			Cloud.first = (Cloud.first + N) % N;
			Cloud.second = (Cloud.second + N) % N;
		}

		// Increase
		for (auto& Cloud : Clouds)
			Waters[Cloud.first][Cloud.second] += 1;

		// WaterCopy
		for (auto& Cloud : Clouds)
		{
			int ValidSpaceCount = 0;
			for (int i = 1; i < 8; i += 2)
			{
				int Y = Cloud.first + DirY[i];
				int X = Cloud.second + DirX[i];

				if (0 <= X && X < N && 0 <= Y && Y < N)
					ValidSpaceCount += Waters[Y][X] ? 1 : 0;
			}
			Waters[Cloud.first][Cloud.second] += ValidSpaceCount;
		}
		// CloudDelete
		for (const auto& Cloud : Clouds)
			Mark[Cloud.first][Cloud.second] = true;
		Clouds.clear();

		// MakeCloud
		for (int i = 0; i < N; ++i)
		{
			for (int j = 0; j < N; ++j)
			{
				if (Mark[i][j])
				{
					Mark[i][j] = false;
					continue;
				}

				if (Waters[i][j] < 2)
					continue;
				Waters[i][j] -= 2;
				Clouds.emplace_back(i, j);
			}
		}
	}

	int WaterSum = 0;
	for (int i = 0; i < N; ++i)
		for (int j = 0; j < N; ++j)
			WaterSum += Waters[i][j];
	std::cout << WaterSum;
}