//头文件声明 
#include <conio.h>  /*实时输入函数getch需要用到的头文件*/ 
#include <stdlib.h> /*后续用到退出程序exit（）函数头文件*/
#include <string.h>  /* 添加字符串操作头文件 */
#include <windows.h> /* 添加Windows API头文件，用于获取路径 */

// 全局变量声明初始化 
int treasures = 0;  // 定义并初始化宝藏数量为0
int count=0;        // 初始化已找到的宝藏数量为0
int energy_lose=0;  // 初始化小黄鸭的消耗体力初始值0
int x = 1, y = 1;   // 初始化小黄鸭的初始位置（1，1）
char allstep[500];  // 初始化步数
int step=0;
char map[21][21] = {0};  // 地图数据
int map_rows = 0, map_cols = 0;  // 记录地图的实际尺寸 


// 函数声明
void DrawMap_1(int x, int y);
void Move(int *x, int *y,char direction);
void Update(int x, int y);
int Input();
int Choice();
void ProgramMode(char *program);
int LoadMapFromFile(const char *filename);  // 从文件加载地图
