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

enum EDir { Left, Down, Right, Up };

enum { Max = 5 };

int Grid[Max][Max] =
{
	0, 0, 2, 0 ,0,
	0, 10, 7, 1 ,0,
	5, 0, 0, 0 ,0,
	0, 10, 7, 1 ,0,
	0, 0, 2, 0 ,0
};

int N;
int Arr[500][500] = { 0 };
int DirX[4] = { -1, 0, 1, 0 };
int DirY[4] = { 0, 1, 0, -1 };

void Rotate(int InPosX, int InPosY, int* OutGridX, int* OutGridY, EDir InDir = Left)
{
	for (EDir Dir = Left; Dir < InDir; Dir = EDir(Dir + 1))
	{
		int Temp = InPosX;
		InPosX = Max - 1 - InPosY;
		InPosY = Temp;
	}
	*OutGridX = InPosX;
	*OutGridY = InPosY;
}

int Move(int& InOutX, int& InOutY, EDir InDir)
{
	if (InOutX == 0 && InOutY == 0)
		return 0;

	int Sum = 0;

	InOutX += DirX[InDir];
	InOutY += DirY[InDir];

	int Values[5][5] = { 0 };
	int Sum_NotA = 0;
	for (int i = 0; i < 5; ++i)
	{
		for (int j = 0; j < 5; ++j)
		{
			int Ratio = Grid[i][j];
			Values[i][j] = Arr[InOutY][InOutX] * Ratio / 100;
			Sum_NotA += Values[i][j];
		}
	}

	Values[2][1] += Arr[InOutY][InOutX] - Sum_NotA;
	Arr[InOutY][InOutX] = 0;

	for (int i = 0; i < 5; ++i)
	{
		for (int j = 0; j < 5; ++j)
		{
			int GridX, GridY;
			Rotate(j, i, &GridX, &GridY, InDir);

			int X = InOutX + j - 2;
			int Y = InOutY + i - 2;
			if (X >= 0 && X < N && Y >= 0 && Y < N)
				Arr[Y][X] += Values[GridY][GridX];
			else
				Sum += Values[GridY][GridX];
		}
	}
	return Sum;
}
int main()
{
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);
	std::cout.tie(nullptr);

	std::cin >> N;

	for (size_t i = 0; i < N; ++i)
		for (size_t j = 0; j < N; ++j)
			std::cin >> Arr[i][j];

	int PosX = N / 2;
	int PosY = N / 2;
	int CycleCount = 0;
	size_t MoveDistance = 1;
	EDir Dir = Left;

	int SumOfOut = 0;

	while (true)
	{
		for (size_t i = 0; i < MoveDistance; ++i)
			SumOfOut += Move(PosX, PosY, Dir);

		if (PosX == 0 && PosY == 0)
			break;

		Dir = static_cast<EDir>((Dir + 1) % 4);
		CycleCount += 1;
		if (CycleCount == 2)
		{
			MoveDistance += 1;
			CycleCount = 0;
		}
	}

	std::cout << SumOfOut;
	return 0;
}
