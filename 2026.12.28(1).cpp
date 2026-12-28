/*
5. 模式字符串匹配1
【问题描述】:在当前目录下的文件string.in中查找给定的字符串，并将查找到的字符串和行号输出到当前目录下的文件string.out中。要求：
1）从键盘输入给定的字符串，该字符串中只包含大小写字母、数字字符、中括号字符'['和']'，以及字符'^'。字符串的长度不超过20。
2）字符'^'只能出现在中括号内，且只能作为中括号内的第一个字符出现。除了字符'^'，中括号中至少包含一个以上的字母或数字。
3）在给定字符串中，中括号最多出现一次，也可以不出现。若出现中括号，则中括号内的第一字符一定是字符'^'，表示该位置上的字符与中括号内的所有字符都不相同时，匹配成功。
4）查找字符串时大小写无关。
5）先输出查到的行号（行号从1开始），行号后跟冒号':'，然后是查找到的字符串，多个字符串之间用逗号','隔开。各行之间用一个回车换行符隔开。
【输入形式】:
首先从标准输入（键盘）读入一个字符串
从string.in文件中查找该字符串。注意：文件末尾行后可能有回车换行符，也可能没有回车换行符。
【输出形式】:
将查找到的结果输出到文件string.out中。
*/
#include<iostream>
#include<string>
#include<fstream>

using namespace std;

void all_small(string& s) {                      //将输入的XXX[^XXX]XXX全转为小写（取引用在原串上面改）
	for (int i = 0; i < s.size(); i++) {
		if (s[i] >= 'A' && s[i] <= 'Z') {
			s[i] = s[i] - 'A' + 'a';
		}
	}
}

string all_small2(string s) {                  //这里是将在.in文件中读入的暂时变量的全小写串拿去比较
	all_small(s);
	return s;
}

int main() {
	ifstream is("string.in");
	ofstream os("string.out");
	string check = "";
	cin >> check;
	all_small(check);

	int pos_f = check.find('[');
	int pos_b = check.find(']');
	bool hasBracket = (pos_f != string::npos && pos_b != string::npos);              //定位[]的位置

	string bad = "", start = check, end = "";
	if (hasBracket) {
		bad = check.substr(pos_f + 2, pos_b - (pos_f + 2));                  //找到不要的字符
		start = check.substr(0, pos_f);                            //[前字符
		end = check.substr(pos_b + 1);                              //]后字符
	}

	string line = "";
	int linenum = 0;
	while (getline(is, line)) {
		linenum++;
		string line_low = all_small2(line);
		int pos = 0;
		bool first = true;

		while (true) {
			int fpos_f = line_low.find(start, pos);
			if (fpos_f == string::npos) break;

			if (!hasBracket) {
				if (first) { os << linenum << ":"; first = false; }                              //采取读入判断，若为真，直接输出的策略
				else os << ",";
				os << line.substr(fpos_f, start.size());
				pos = fpos_f + 1;
			}
			else {
				int mid = fpos_f + start.size();
				if (mid < line_low.size() && bad.find(line_low[mid]) == string::npos) {
					int suf = mid + 1;
					if (line_low.compare(suf, end.size(), end) == 0) {
						if (first) { os << linenum << ":"; first = false; }
						else os << ",";
						int totalLen = start.size() + 1 + end.size();
						os << line.substr(fpos_f, totalLen);
					}
				}
				pos = fpos_f + 1;
			}
		}

		if (!first) os << endl;
	}

	is.close();
	os.close();
	return 0;
}
