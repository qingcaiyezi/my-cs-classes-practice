//P8772求和
//该题运用前缀和的优化方法使其运行不超时
#include<iostream>
#include<vector>

using namespace std;

int main() {
	int n = 0;
	cin >> n;
	vector<int> nums(n + 1, 0);            //提前将vector的长度定好，这样可以像数组一样放入元素
	for (int i = 1; i <= n; i++) {
		cin >> nums[i];
	}
	vector<long long> sums(n + 1, 0);
	for (int i = 1; i <= n; i++) {
		sums[i] = sums[i - 1] + nums[i];        //前缀和的关键：sums[i]的值是nums[1]累加到nums[i]，这样在后面需要反复调用的时候就可以显著节省时间，而不必每次都从头加到尾
	}
	long long ans = 0;
	for (int i = 1; i <= n - 1; i++) {
		ans += nums[i] * (sums[n] - sums[i]);    
	}
	cout << ans;
}
