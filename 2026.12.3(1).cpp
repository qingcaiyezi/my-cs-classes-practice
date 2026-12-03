//P2440母材加工
//这几天都在写二分查找的题目，大部分题目的逻辑都是大体相同的。
//逻辑框架大体相同，不同的在于左边界与右边界的含义，以及取到的中间点应该对应题目的哪个判别条件
#include<iostream>
#include<vector>
#include<algorithm>

using namespace std;

int N, n = 0;
vector<int> length;
int ans = 0;

bool check(int l) {
	long long chops = 0;
	for (int x : length) {
		chops += (x / l);
	}
	return chops >= n;
}

int main(){
	cin >> N >> n;
	for (int i = 0; i < N; i++) {
		int k = 0;
		cin >> k;
		length.push_back(k);
	}
	sort(length.begin(), length.end());
	int l = 1;
	int r = length[N - 1];
	while (l <= r) {
		int mid = (l + r) / 2;
		if (check(mid)) {
			ans = mid;
			l = mid + 1;
		}
		else {
			r = mid - 1;
		}
	}
	cout << ans;
}
