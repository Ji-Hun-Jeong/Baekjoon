#include <iostream>
#include <vector>
#include <queue>
#include <stack>
#include <algorithm>
#include <set>
#include <string>
#include <climits>
#include <array>

int N = 0;
int Arr[20][20] = { 0 };
std::array<bool, 20> Selected;
int Min = INT_MAX;

int GetTeamValue(const std::vector<int>& InTeam)
{
	int Value = 0;
	for (int i = 0; i < InTeam.size(); ++i)
	{
		int I = InTeam[i];
		for (int j = 0; j < InTeam.size(); ++j)
		{
			int J = InTeam[j];
			Value += Arr[I][J];
		}
	}

	return Value;
}

void Search(int InIndex, int InNumber)
{
	if (InIndex == N / 2)
	{
		std::vector<int> Team0;
		std::vector<int> Team1;
		for (int i = 0; i < N; ++i)
		{
			if (Selected[i])
				Team0.push_back(i);
			else
				Team1.push_back(i);
		}

		int Value0 = GetTeamValue(Team0);
		int Value1 = GetTeamValue(Team1);

		int Diff = std::abs(Value0 - Value1);

		Min = std::min(Min, Diff);

		return;
	}

	for (int i = InNumber; i < N; ++i)
	{
		Selected[i] = true;

		Search(InIndex + 1, i + 1);

		Selected[i] = false;
	}
}
int main()
{
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);
	std::cout.tie(nullptr);

	std::cin >> N;
	for (int i = 0; i < N; ++i)
		for (int j = 0; j < N; ++j)
			std::cin >> Arr[i][j];

	Search(0, 0);

	std::cout << Min;
}