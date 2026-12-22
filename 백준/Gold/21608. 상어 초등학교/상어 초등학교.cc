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

int N = 0;
int Students[20][20] = { 0 };
int Records[400][7] = { 0 };	// 마지막 5 6에 배치된 곳 매핑
std::array<int, 4> DirY = { -1, 0, 1, 0 };
std::array<int, 4> DirX = { 0, 1, 0, -1 };
bool IsValid(int InY, int InX)
{
	return 0 <= InY && InY < N && 0 <= InX && InX < N;
}

int GetAdjLikeCount(int InY, int InX, int InRecordIndex)
{
	int Sum = 0;
	for (int k = 0; k < 4; ++k)
	{
		int AdjY = InY + DirY[k];
		int AdjX = InX + DirX[k];
		if (IsValid(AdjY, AdjX) == false)
			continue;
		// 좋아하는 애면
		for (int i = 1; i < 5; ++i)
		{
			if (Students[AdjY][AdjX] == Records[InRecordIndex][i])
			{
				Sum += 1;
				break;
			}
		}
	}
	return Sum;
}

std::pair<int, int> Depoly(int InRecordIndex)
{
	// 비어있는 칸 중에서 좋아하는 애가 가장 많은 칸들을 뽑는다.
	int MaxLikeStudentCount = -1;
	std::vector<std::pair<int, int>> Candidates;
	for (int i = 0; i < N; ++i)
	{
		for (int j = 0; j < N; ++j)
		{
			if (Students[i][j] != 0)
				continue;
			int LikeStudentCount = GetAdjLikeCount(i, j, InRecordIndex);

			if (LikeStudentCount < MaxLikeStudentCount)
				continue;
			if (LikeStudentCount > MaxLikeStudentCount)
			{
				Candidates.clear();
				MaxLikeStudentCount = LikeStudentCount;
			}
			Candidates.emplace_back(i, j);
		}
	}

	if (Candidates.size() == 1)
		return Candidates.front();

	// 후보자들 중에서 주변에 빈칸이 가장 많은 것들을 뽑는다.
	int MaxEmptySpaceCount = -1;
	std::vector<std::pair<int, int>> NextCandidates;
	for (const auto& Candidate : Candidates)
	{
		int Y = Candidate.first;
		int X = Candidate.second;

		int EmptySpaceCount = 0;
		for (int j = 0; j < 4; ++j)
		{
			int AdjY = Y + DirY[j];
			int AdjX = X + DirX[j];
			if (IsValid(AdjY, AdjX) == false)
				continue;
			if (Students[AdjY][AdjX] == 0)
				EmptySpaceCount += 1;
		}

		if (EmptySpaceCount < MaxEmptySpaceCount)
			continue;

		if (EmptySpaceCount > MaxEmptySpaceCount)
		{
			NextCandidates.clear();
			MaxEmptySpaceCount = EmptySpaceCount;
		}
		NextCandidates.emplace_back(Y, X);
	}

	if (NextCandidates.size() == 1)
		return NextCandidates.front();

	// 행 -> 열
	std::pair<int, int> Candidate{ N,N };
	for (const auto& YX : NextCandidates)
	{
		int Y = YX.first;
		int X = YX.second;

		if (Y < Candidate.first)
			Candidate = YX;
		else if (Y == Candidate.first)
			Candidate = X < Candidate.second ? YX : Candidate;
	}
	return Candidate;
}
int main()
{
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);
	std::cout.tie(nullptr);

	std::cin >> N;
	for (int i = 0; i < N * N; ++i)
	{
		std::cin >> Records[i][0];
		for (int j = 1; j < 5; ++j)
			std::cin >> Records[i][j];
	}

	for (int i = 0; i < N * N; ++i)
	{
		std::pair<int, int> YX = Depoly(i);
		Students[YX.first][YX.second] = Records[i][0];
		Records[i][5] = YX.first;
		Records[i][6] = YX.second;
	}

	int Sum = 0;
	for (int i = 0; i < N * N; ++i)
	{
		int Y = Records[i][5];
		int X = Records[i][6];

		int LikeCount = GetAdjLikeCount(Y, X, i);
		Sum += LikeCount == 0 ? 0 : std::pow(10, LikeCount - 1);
	}
	std::cout << Sum;
}