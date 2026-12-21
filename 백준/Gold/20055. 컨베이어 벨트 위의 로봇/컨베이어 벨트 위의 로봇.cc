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
int K = 0;

struct TSpace
{
	int Robot = 0;
	int Durability = 0;

	bool IsSafe() { return Durability > 0; }
	bool IsOnRobot() { return Robot > 0; }
	void OffRobot() { Robot = 0; }
	void OnRobot() { Robot = 1; Durability -= 1; }
};

std::array<TSpace, 200> Spaces;

void RotateBelt()
{
	std::rotate(Spaces.begin(), Spaces.begin() + 2 * N - 1, Spaces.begin() + 2 * N);

	TSpace& EndSpace = Spaces[N - 1];
	if (EndSpace.IsOnRobot())
		EndSpace.OffRobot();
}

void MoveRobots()
{
	for (int i = N - 1; i >= 0; --i)
	{
		TSpace& Src = Spaces[i];
		TSpace& Dst = Spaces[i + 1];
		if (Src.IsOnRobot() == false)
			continue;
		if (Dst.IsSafe() == false)
			continue;
		if (Dst.IsOnRobot())
			continue;

		Src.OffRobot();
		Dst.OnRobot();

		if (i + 1 == N - 1)
			Dst.OffRobot();
	}
}

void AddRobot()
{
	TSpace& StartSpace = Spaces[0];
	if (StartSpace.IsSafe() == false)
		return;
	StartSpace.OnRobot();
}

int GetBrokenSpaceCount()
{
	int Sum = 0;
	for (int i = 0; i < 2 * N; ++i)
		if (Spaces[i].IsSafe() == false)
			Sum += 1;
	return Sum;
}

int main()
{
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);
	std::cout.tie(nullptr);

	std::cin >> N;
	std::cin >> K;

	for (int i = 0; i < 2 * N; ++i)
		std::cin >> Spaces[i].Durability;

	int Count = 1;
	while (true)
	{
		RotateBelt();
		MoveRobots();
		AddRobot();
		int BrokenSpaceCount = GetBrokenSpaceCount();
		if (BrokenSpaceCount >= K)
			break;
		Count += 1;
	}

	std::cout << Count;
}