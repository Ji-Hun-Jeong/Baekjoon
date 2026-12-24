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

enum { Max = 20 };
int N = 0;
int M = 0;
int Map[Max][Max] = { 0 };

int DirY[4] = { 0,0,-1,1 };
int DirX[4] = { 1,-1,0,0 };
bool IsValid(int InY, int InX)
{
	return 0 <= InY && InY < N && 0 <= InX && InX < M;
}

int main()
{
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);
	std::cout.tie(nullptr);

	int X, Y, CommandCount;
	std::cin >> N >> M >> Y >> X >> CommandCount;
	for (int i = 0; i < N; ++i)
		for (int j = 0; j < M; ++j)
			std::cin >> Map[i][j];

	// front, down, back, up, left, right
	int Dice[6] = { 0 };
	while (CommandCount--)
	{
		int Command;
		std::cin >> Command;
		Command -= 1;

		int NY = Y + DirY[Command];
		int NX = X + DirX[Command];

		if (IsValid(NY, NX) == false)
			continue;

		Y = NY;
		X = NX;
		switch (Command)
		{
		case 0:
		{
			int Temp = Dice[4];
			Dice[4] = Dice[1];
			Dice[1] = Dice[5];
			Dice[5] = Dice[3];
			Dice[3] = Temp;
			break;
		}
		case 1:
		{
			int Temp = Dice[3];
			Dice[3] = Dice[5];
			Dice[5] = Dice[1];
			Dice[1] = Dice[4];
			Dice[4] = Temp;
			break;
		}
		case 2:
			std::rotate(Dice, Dice + 1, Dice + 4);
			break;
		case 3:
			std::rotate(Dice, Dice + 3, Dice + 4);
			break;
		default:
			break;
		}

		if (Map[Y][X] == 0)
			Map[Y][X] = Dice[1];
		else
		{
			Dice[1] = Map[Y][X];
			Map[Y][X] = 0;
		}

		std::cout << Dice[3] << '\n';
	}
}