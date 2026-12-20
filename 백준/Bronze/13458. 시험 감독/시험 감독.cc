#include <iostream>
#include <vector>
#include <queue>
#include <stack>
#include <algorithm>
#include <set>
#include <string>
#include <limits>
#include <array>

std::array<int, 1000000> Classes;

size_t Count(int InClass, int InMain, int InSub)
{
	size_t Sum = 0;
	int StudentCount = Classes[InClass];

	StudentCount = std::max(StudentCount - InMain, 0);
	Sum += 1;

	Sum += (StudentCount + InSub - 1) / InSub;

	return Sum;
}

int main()
{
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);
	std::cout.tie(nullptr);

	int N = 0;
	std::cin >> N;

	for (size_t i = 0; i < N; ++i)
		std::cin >> Classes[i];

	int Main, Sub;
	std::cin >> Main >> Sub;

	size_t Sum = 0;
	for (size_t i = 0; i < N; ++i)
		Sum += Count(i, Main, Sub);

	std::cout << Sum;
}
