#include <iostream>
#include <vector>
#include <queue>
#include <stack>
#include <algorithm>
#include <set>
#include <string>
#include <limits>
#include <array>

struct TInfo
{
	int Period = 0;
	int Value = 0;
};

std::array<TInfo, 15> Infos;
std::array<int, 15> Dp = { 0 };
int N;

int GetMaxValue(int InDay)
{
	if (InDay >= N)
		return 0;

	if (Dp[InDay] == 0)
	{
		const TInfo& TodayInfo = Infos[InDay];
		int NextDay = InDay + TodayInfo.Period;

		int SelectValue = 0;
		if (NextDay <= N)
			SelectValue += GetMaxValue(NextDay) + TodayInfo.Value;

		int NotSelectValue = GetMaxValue(InDay + 1);
		Dp[InDay] = std::max(SelectValue, NotSelectValue);
	}

	return Dp[InDay];
}

int main()
{
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);
	std::cout.tie(nullptr);

	std::cin >> N;

	for (int i = 0; i < N; ++i)
		std::cin >> Infos[i].Period >> Infos[i].Value;

	int Value = GetMaxValue(0);
	std::cout << Value;
}
