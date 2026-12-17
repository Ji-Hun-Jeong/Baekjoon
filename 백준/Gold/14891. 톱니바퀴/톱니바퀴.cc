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
		for (size_t i = 0; i < InStr.size(); ++i)
			Components[i] = EPole(InStr[i] - '0');
	}
	void Rotate(EDir InDir)
	{
		Standard -= InDir;
		if (Standard < 0)
			Standard = 7;
		if (Standard >= 8)
			Standard = 0;
	}
	EPole GetPole(EDir InDir) const
	{
		int Index = 0;
		if (InDir == Left)
		{
			Index = Standard - 2;
			if (Index < 0)
				Index = 8 + Index;
		}
		else
		{
			Index = Standard + 2;
			Index = Index % 8;
		}

		return Components[Index];
	}
	EDir GetProgressDir(const CGear& InAroundGear, EDir InAroundGearRotateDir, bool bInAroundRight) const
	{
		if (InAroundGearRotateDir == None)
			return None;

		if (bInAroundRight)
		{
			EPole MyRightPole = GetPole(Right);
			EPole AroundGearLeftPole = InAroundGear.GetPole(Left);
			if (MyRightPole == AroundGearLeftPole)
				return None;
		}
		else
		{
			EPole MyLeftPole = GetPole(Left);
			EPole AroundGearRightPole = InAroundGear.GetPole(Right);
			if (MyLeftPole == AroundGearRightPole)
				return None;
		}
		if (InAroundGearRotateDir == Left)
			return Right;
		else
			return Left;
	}

	bool Is12S()
	{
		return Components[Standard] == S;
	}
private:
	std::array<EPole, 8> Components = { N };
	int Standard = 0;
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

		std::array<EDir, 4> CurrentDirs;
		CurrentDirs[--NumOfGear] = EDir(Dir);

		for (int i = NumOfGear + 1; i < 4; ++i)
		{
			EDir LeftGearDir = CurrentDirs[i - 1];
			const CGear& LeftGear = Gears[i - 1];
			const CGear& CurrentGear = Gears[i];
			EDir FinalDir = CurrentGear.GetProgressDir(LeftGear, LeftGearDir, false);
			CurrentDirs[i] = FinalDir;
		}

		for (int i = NumOfGear - 1; i >= 0; --i)
		{
			EDir RightGearDir = CurrentDirs[i + 1];
			const CGear& RightGear = Gears[i + 1];
			const CGear& CurrentGear = Gears[i];
			EDir FinalDir = CurrentGear.GetProgressDir(RightGear, RightGearDir, true);
			CurrentDirs[i] = FinalDir;
		}

		for (size_t i = 0; i < CurrentDirs.size(); ++i)
		{
			CGear& Gear = Gears[i];
			Gear.Rotate(CurrentDirs[i]);
		}
	}

	int Score = 0;
	Score += Gears[0].Is12S() ? 1 : 0;
	Score += Gears[1].Is12S() ? 2 : 0;
	Score += Gears[2].Is12S() ? 4 : 0;
	Score += Gears[3].Is12S() ? 8 : 0;

	std::cout << Score;
}
