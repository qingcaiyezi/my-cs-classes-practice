//P12139 黑白棋 通用版
//这道题用于练习dfs深搜算法
#include<iostream>
using namespace std;
int grid[7][7];											//0为白棋，1为黑棋，-1为无            （这里其实也可以通过vector<vector<int>> grid实现nxn）
void ini() {
	for (int i = 0; i < 6; i++) {
		for (int j = 0; j < 6; j++) {
			grid[i][j] = -1;
		}
	}
	/*grid[0][0] = 1;
	grid[0][1] = 0; 
	grid[0][3] = 0;
	grid[1][3] = 0;
	grid[2][4] = 0; 
	grid[2][5] = 0;
	grid[4][2] = 1; 
	grid[4][5] = 1;
	grid[5][1] = 0; 
	grid[5][4] = 1;*/
}

bool check(int r, int c) {								//根据题目要求写判断函数
	//情况1：同一行不能出现3个以上同样的棋子
	int ct0 = 0, ct1 = 0;
	for (int j = 0; j < 6; j++) {
		switch (grid[r][j]) {
		case (0): 
			ct0++; 
			break;
		case (1):
			ct1++;
			break;
		}
	}
	if (ct0 > 3 || ct1 > 3) {
		return false;
	}
	//情况2：同一列不能出现3个以上同样的棋子
	int rt0 = 0, rt1 = 0;
	for (int j = 0; j < 6; j++) {
		switch (grid[j][c]) {
		case (0):
			rt0++;
			break;
		case (1):
			rt1++;
			break;
		}
	}
	if (rt0 > 3 || rt1 > 3) {
		return false;
	}
	//情况三：横向不能有三连
	for (int j = 0; j <= 3; j++) {
		if (grid[r][j] != -1 && grid[r][j] == grid[r][j + 1] && grid[r][j] == grid[r][j + 2])
			return false;
	}
	//情况四：纵向不能有三连
	for (int j = 0; j <= 3; j++) {
		if (grid[j][c] != -1 && grid[j][c] == grid[j + 1][c] && grid[j][c] == grid[j + 2][c])
			return false;
	}

	return true;
}

bool rowunique(int r) {									//检查行的唯一性
	for (int i = 0; i < 6; i++) {						//遍历
		if (i == r) continue;							//不和自己比
		bool filled = true;
		bool same = true;
		for (int j = 0; j < 6; j++) {
			if (grid[i][j] == -1) { filled = false; break; }		//如果这一行没满，不比了
			if (grid[i][j] != grid[r][j]) same = false;				//一旦出现有不一样的就可以是false了
		}
		if (filled && same) return false;					
	}
	return true;
}

// 列同理
bool colUnique(int c) {
	for (int j = 0; j < 6; j++) {
		if (j == c) continue;
		bool filled = true;
		bool same = true;
		for (int i = 0; i < 6; i++) {
			if (grid[i][j] == -1) { filled = false; break; }
			if (grid[i][j] != grid[i][c]) same = false;
		}
		if (filled && same) return false;
	}
	return true;
}


void dfs(int idx) {										//采用idx优化表示：一共36个格子
	if (idx == 36) {									//递归终止条件
		for (int r = 0; r < 6; r++) {
			for (int c = 0; c < 6; c++) {
				cout << grid[r][c];
			}
		}
		return;
	}
	int r = idx / 6;									//顺序：从左往右，从上往下
	int c = idx % 6;

	if (grid[r][c] != -1) {								//如果某个格子有旗子了，去搜索下一个格子
		dfs(idx + 1);
		return;
	}
		
	for (int i = 0; i <= 1; i++) {						//开始考察放0和放1的情况
		grid[r][c] = i;

		if (check(r, c)) {								//初步检查可行后进入唯一性判断
			bool rowfull = true;
			for (int k = 0; k < 6; k++) {
				if (grid[r][k] == -1)	rowfull = false;
			}
			bool colfull = true;
			for (int k = 0; k < 6; k++) {
				if (grid[k][c] == -1)	colfull = false;
			}

			if ((!rowfull || rowunique(r)) && (!colfull || colUnique(c))) {				//继续的条件
				dfs(idx + 1);
			}
		}
		grid[r][c] = -1;			//搜索算法很重要的步骤：回溯
	}
}






int main() {
	ini();
  for (int r = 0; r < 6; r++) {
		for (int c = 0; c < 6; c++) {
			cin >> grid[r][c];
		}
	}
	dfs(0);
}
