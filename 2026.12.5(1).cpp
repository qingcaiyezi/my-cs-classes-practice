//P1182 数列分段（第二版）
#include<iostream>
#include<vector>
#include<algorithm>
#define int long long

using namespace std;

int N, M;
vector<int> nums;

bool check(int m) {
	int cnt_n = 1;
	int cnt_a = 0;
	for (int pos = 0; pos < N; pos++) {
		if (cnt_a + nums[pos] <= m) {
			cnt_a += nums[pos];
		}
		else {
			cnt_n++;
			cnt_a = nums[pos];
		}
	}
	return cnt_n <= M;
}

signed main() {
	cin >> N >> M;
	int max_num = 0;
	int sum = 0;
	for (int i = 0; i < N; i++) {
		int k = 0;
		cin >> k;
		nums.push_back(k);
		sum += k;
		if (k > max_num) max_num = k;
	}

	int l = max_num; 
	int r = sum;
	int ans = sum;

	while (l <= r) {
		int mid = l + (r - l) / 2;
		if (check(mid)) {
			ans = mid;
			r = mid - 1;
		}
		else {
			l = mid + 1;
		}
	}
	cout << ans << endl;
	return 0;
}
