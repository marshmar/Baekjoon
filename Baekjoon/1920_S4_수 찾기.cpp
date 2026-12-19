#include<iostream>
#include<vector>
#include<algorithm>
using namespace std;

vector<long long> nums;
long long N, M;

int binarySearch(long long target)
{
	int l = 0, r = N - 1, mid = 0;
	while (l <= r)
	{
		mid = (l + r) / 2;
		if (nums[mid] > target)
		{
			r = mid - 1;
		}
		else if (nums[mid] < target)
		{
			l = mid + 1;
		}
		else
		{
			return 1;
		}
	}

	return 0;
}

int main()
{
	ios_base::sync_with_stdio(false);
	cin.tie(NULL); cout.tie(NULL);

	cin >> N;
	nums.resize(N);

	for (int i = 0; i < N; i++)
	{
		cin >> nums[i];
	}
	sort(nums.begin(), nums.end());

	cin >> M;
	for (int i = 0; i < M; i++)
	{
		long long num;
		cin >> num;

		cout << binarySearch(num) << "\n";
	}
	return 0;
}