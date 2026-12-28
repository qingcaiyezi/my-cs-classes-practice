//P12140 [蓝桥杯 2025 省 A] 抽奖
//是一道普通的模拟题，细心按照题目要求编写即可
#include<iostream>
#include<vector>
#include<algorithm>

using namespace std;

int n = 0;      //转轮大小

bool condi3(int s1, int s2, int s3) {
	vector<int> s;
	s.push_back(s1);
	s.push_back(s2);
	s.push_back(s3);
	sort(s.begin(), s.end());
	if (s[1] == s[0] + 1 && s[2] == s[1] + 1) {
		return true;
	}
	else return false;
}
    
int score_cal(int s1, int s2, int s3) {                              //各种条件通过else-if与return逻辑防止“击穿”
	if (s1 == s2 && s2 == s3 && s3 == s1) {    
		return 200;
	}
	else if (s1 == s2 || s1 == s3 || s2 == s3) {
		return 100;
	}
	else if (s2 == s1 + 1 && s3 == s2 + 1) {
		return 200;
	}
	else if (condi3(s1, s2, s3)) {
		return 100;
	}
	else return 0;
}

int main() {
	int ans = 0;
	cin >> n;
	vector<vector<int>> roll;					//每个转轮
	for (int i = 0; i < 3; i++) {
		vector<int> cnt;
		for (int j = 0; j < n; j++) {
			int k = 0;
			cin >> k;
			cnt.push_back(k);
		}
		roll.push_back(cnt);
	}
	int times = 0;
	cin >> times;
	int ptr1 = 0;
	int ptr2 = 0;
	int ptr3 = 0;
	for (int i = 0; i < times; i++) {
		int diff1, diff2, diff3;
		cin >> diff1 >> diff2 >> diff3;
		int newpos1 = (ptr1 + diff1) % n;                      //取模实现“转盘”逻辑
		int newpos2 = (ptr2 + diff2) % n;
		int newpos3 = (ptr3 + diff3) % n;
		ans += score_cal(roll[0][newpos1], roll[1][newpos2], roll[2][newpos3]);
		ptr1 = newpos1;
		ptr2 = newpos2;
		ptr3 = newpos3;
	}
	cout << ans;
}
