//P18370 循环展览。
//这道题重点在于对纯模拟思路的优化：先走一次，根据走完后的情况判断结果
#include<iostream>
#include<vector>
#include<string>

using namespace std;


long long site = 0;
int dir = 1;				//1为正，-1为负

int oper(string S) {
	for (int i = 0; i < S.size(); i++) {
		switch (S[i]) {
			case 'F': {
				if (dir == 1) {
					site++;
				}
				else {
					site--;
				}
				break;
			}
			case 'B': {
				if (dir == 1) {
					site--;
				}
				else {
					site++;
				}
				break;
			}
			case 'M': {
				if (dir == 1) {
					dir = -1;
				}
				else {
					dir = 1;
				}
				break;
			}
		}
	}
	return dir;
}


int main() {
	string S;
	int leng = 0;
	int times = 0;
	cin >> leng >> times;
	cin >> S;
	oper(S);
	long long diff = site - 0;
	if (dir == 1) {                                //从此处开始优化。判断是会一直走下去，还是会来回震荡。
		cout << diff * times << " " << 0;
		return 0;
	}
	if (dir == -1) {
		if (times % 2 == 0) {
			cout << 0 << " " << 0;
			return 0;
		}
		else {
			cout << diff << " " << 1;
			return 0;
		}
	}
}
