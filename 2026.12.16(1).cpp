//P10387 训练士兵 贪心算法
#include<iostream>
#include<algorithm>
#include<vector>
#define int long long

using namespace std;

class Soilder {
public:
	Soilder(int c, int t) {
		times = t;
		costs = c;
	}

	int getC() {
		return costs;
	}
	int getT() {
		return times;
	}
private:
	int times = 0;
	int costs = 0;
};

bool cmp(Soilder a, Soilder b) {
	return a.getT() > b.getT();
}

int n, cop = 0;

signed main() {
	cin >> n >> cop;
	vector<Soilder> s;                      //利用vector创建类对象容器
	for (int i = 0; i < n; i++) {
		int time, cost;
		cin >> cost >> time;
		s.push_back(Soilder(cost, time));      //push_back内调用构造函数
	}
	sort(s.begin(), s.end(), cmp);
	int ans = 0, p = 0;
	for (int i = 0; i < n; i++) {
		p += s[i].getC();                     //先把单人训练要用的价钱加上
		int delta = s[i].getT() - (i + 1 < n ? s[i + 1].getT() : 0);      //轮数差距
		if (p > cop) {                      //如果单人训练花的钱多，转为打包
			ans += cop * delta;
		}
		else {
			ans += p * delta;
		}
	}

	cout << ans << endl;
	return 0;
}
