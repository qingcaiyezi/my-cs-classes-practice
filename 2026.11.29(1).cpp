//P5019和P1969，是两道一样的题
#include<iostream>
#include<vector>
using namespace std;
int main() {
	vector<int> dip;
	int q = 0;
	cin >> q;
	for (int i = 0; i < q; i++) {
		int k = 0;
		cin >> k;
		dip.push_back(k);
	}
	int ans = dip[0];
	for (int k = 0; k < dip.size() - 1; k++) {
		if (dip[k] < dip[k + 1]) {
			ans += (dip[k + 1] - dip[k]);
		}
	}
	cout << ans;
}
//这里的贪心算法就是在找“上坡”，以第一个值为基准，以2为单位滑动窗口，窗口中每遇见“上坡”就将差值加进基准值里，就能得到答案了。
