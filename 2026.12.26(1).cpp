//交叉引用生成器
/*【问题描述】
"交叉引用生成器"（cross-refrencer）是指具有如下功能的程序：
对输入的一篇文档，统计出现的所有单词及其所在行号。将其结果以规定格式输出。
【输入形式】
程序从文件crossin.txt读入一篇文档。该文档由若干行组成，每行中包含一系列单词。
行号由1开始计数。该文档中单词总量不超过200，每个单词长度最大不超过20个字符。
【输出形式】
将输入文档中所有出现的单词及其所在行号输出到文件crossout.txt中。
输出有若干行，每一行都是文档中出现的一个单词。按如下规格输出：
word:line1,line2, ... ,lineN
其中word是单词，后面紧跟一个冒号，然后是以逗号隔开的出现行号line1，line2，等等。在该行上各字符紧密输出，不使用空格分隔。在输出时遵循以下规定：
1.        只输出所有由英文字母（包括连字符）构成的单词，数字或包含其它特殊字符的单词不用输出，而且连字符不能作为单词首字符。先输出大写A—Z开头的字符，再输出小写a—z开头的字符。
2.        各单词后面的行号从小到大排列。行号不重复打印，亦即如果一个单词在一行内多次出现，则只打印一次该行号。
3.        统计的单词不包括如下四个单词：
           a
           an
           the
           and
*/
#include<iostream>
#include<string>
#include<fstream>
#include<vector>
#include<map>
#include<set>

using namespace std;

map<string, set<int>> words;

bool addyes(char A) {
    if ((A >= 'A' && A <= 'Z') || (A >= 'a' && A <= 'z') || (A == '-')) return true;
    else return false;
}

bool addwordyes(string w) {
    if (w.empty()) return false;
    if (w[0] == '-') return false;
    if ((w != "a") && (w != "an") && (w != "the") && (w != "and")) {
        return true;
    }
    return false;
}

int main() {
    ifstream is("crossin.txt");
    ofstream os("crossout.txt");
    string line;
    int linenum = 0;
    while (getline(is, line)) {
        linenum++;
        string single_word = "";
        bool bad = false;
        for (int i = 0; i < line.size(); i++) {
            if (addyes(line[i])) {
                single_word += line[i];
            }
            else if (line[i] == ' ' || line[i] == '\t' || line[i] == '.' || line[i] == ',' || line[i] == ';' || line[i] == ':' || line[i] == '!' || line[i] == '?') {

                if (!bad && addwordyes(single_word)) {
                    words[single_word].insert(linenum);
                }
                single_word = "";
                bad = false;
            }
            else {
                bad = true;
            }
        }
        if (!bad && addwordyes(single_word)) {
            words[single_word].insert(linenum);
        }
    }

    for (auto it = words.begin(); it != words.end(); it++) {
        if (it->first == "") continue;
        os << it->first << ":";
        bool maohao = true;
        for (int l : it->second) {
            if (maohao) {
                os << l;
                maohao = false;
            }
            else {
                os << "," << l;
            }
        }
        os << endl;
    }
    is.close();
    os.close();
}
