#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <cmath>
using namespace std;
int n;
int Min = 2147483647;
vector<int>* pVec;
bool check[20] = { false };
int arr[10] = { 0 };
int cal(vector<int>& vec)
{
	int sum = 0;
	for (int i = 0; i < vec.size(); ++i)
	{
		for (int j = i + 1; j < vec.size(); ++j)
		{
			int si = vec[i] - 1;
			int sj = vec[j] - 1;
			int value = pVec[si][sj] + pVec[sj][si];
			sum += value;
		}
	}
	return sum;
}
void dfs(int cnt, int x)
{
	if (cnt == n / 2)
	{
		// arr에 없는 수와 있는 수들로 능력치 구함
		vector<int> exist;
		vector<int> nexist;
		for (int i = 0; i < n; ++i)
		{
			if (check[i])
				exist.push_back(i + 1);
			else
				nexist.push_back(i + 1);
		}
		int result = abs(cal(exist) - cal(nexist));
		if (result < Min)
			Min = result;
		return;
	}
	for (int i = x; i < n; ++i)
	{
		if (!check[i])
		{
			check[i] = true;
			arr[cnt] = i + 1;
			dfs(cnt + 1, i + 1);
			check[i] = false;
		}
	}
}
int main()
{
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);
	cin >> n;
	pVec = new vector<int>[n];
	for (int i = 0; i < n; ++i)
	{
		pVec[i].reserve(n);
	}
	int num = 0;
	for (int i = 0; i < n; ++i)
	{
		for (int j = 0; j < n; ++j)
		{
			cin >> num;
			pVec[i].push_back(num);
		}
	}
	dfs(0,0);
	cout << Min;
}
