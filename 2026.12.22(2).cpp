//P18368难度排序
//该题是一道考验细心的模拟题
#include<iostream>
#include<string>
#include<vector>

using namespace std;

int main() {
	int n = 0, st = 0;
	cin >> n >> st;
	string line;
	cin >> line;
	vector<string> probs;
	string cur = "";
	for (int i = 0; i < line.size(); i++) {
		if (line[i] != '<') {
			cur += line[i];
		}
		else {
			probs.push_back(cur);
			cur = "";
		}
	}
	probs.push_back(cur);
	int curt = 0;
	for (int i = 0; i < probs.size(); i++) {
		curt += probs[i].size();
		if (curt >= st) {
			cout << probs[i];
			return 0;
		}
	}
}
