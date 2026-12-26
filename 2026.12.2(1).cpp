//P1102 A-B数对
//upper_bound和lower_bound在二分查找中是很重要也很常用的两个函数，要掌握
#include<iostream>
#include<vector>
#include<algorithm>

using namespace std;

long long N, C;
vector<long long> nums;
long long ans = 0;

int main() {
	cin >> N >> C;
	for (int i = 0; i < N; i++) {
		long long k = 0;
		cin >> k;
		nums.push_back(k);
	}
	sort(nums.begin(), nums.end());
	for (long long x : nums) {					//遍历A - B = C 中的A
		long long tar = x - C;					//现在就知道要找的B是几
		int posl = lower_bound(nums.begin(), nums.end(), tar) - nums.begin();                            //第一个位置：第一个 <= B的
		int posr = upper_bound(nums.begin(), nums.end(), tar) - nums.begin();                            //第二个位置：第一个 > B 的
		ans += (posr - posl);                                                                            //两个位置相减就是要找的B的个数
	}
	cout << ans;
}
