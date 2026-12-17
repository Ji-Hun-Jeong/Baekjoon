#include <iostream>
#include <vector>
#include <queue>
#include <stack>
#include <algorithm>
#include <set>
#include <string>
#include <sstream>
#include <limits>
#include <array>

enum EDir { Left = -1, None = 0, Right = 1 };
enum EPole { N = 0, S = 1 };

class CGear
{
public:
	void SetComponents(const std::string& InStr)
	{
		Components = InStr;
	}
	void Rotate(EDir InDir)
	{
		if (InDir == None)
			return;

		if (InDir == Left)
			std::rotate(Components.begin(), Components.begin() + 1, Components.end());
		else
			std::rotate(Components.begin(), Components.end() - 1, Components.end());
	}
	EPole GetPole(EDir InDir) const
	{
		int Index = 0;
		if (InDir == Left)
			Index = 6;
		else
			Index = 2;

		return EPole(Components[Index] - '0');
	}

	bool Is12S()
	{
		return Components[0] - '0' == S;
	}
private:
	std::string Components;

};

int main()
{
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);
	std::cout.tie(nullptr);

	std::array<CGear, 4> Gears;
	for (size_t i = 0; i < 4; ++i)
	{
		std::string Str;
		std::getline(std::cin, Str);
		Gears[i].SetComponents(Str);
	}

	int K = 0;
	std::cin >> K;
	while (K--)
	{
		int NumOfGear, Dir;
		std::cin >> NumOfGear >> Dir;

		std::array<EDir, 4> CurrentDirs = {};
		CurrentDirs[--NumOfGear] = EDir(Dir);

		for (int i = NumOfGear + 1; i < 4; ++i)
		{
			const CGear& LeftGear = Gears[i - 1];
			const CGear& CurrentGear = Gears[i];
			if (LeftGear.GetPole(Right) == CurrentGear.GetPole(Left))
				break;

			CurrentDirs[i] = EDir(-CurrentDirs[i - 1]);
		}

		for (int i = NumOfGear - 1; i >= 0; --i)
		{
			const CGear& RightGear = Gears[i + 1];
			const CGear& CurrentGear = Gears[i];
			if (RightGear.GetPole(Left) == CurrentGear.GetPole(Right))
				break;

			CurrentDirs[i] = EDir(-CurrentDirs[i + 1]);
		}

		for (size_t i = 0; i < CurrentDirs.size(); ++i)
		{
			CGear& Gear = Gears[i];
			Gear.Rotate(CurrentDirs[i]);
		}
	}

	int Score = 0;
	for (size_t i = 0; i < 4; ++i)
		Score += Gears[i].Is12S() ? (1 << i) : 0;
	std::cout << Score;
}
