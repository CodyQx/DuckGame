//欢迎界面
void Welcome(){
    int ch;
    printf("在遥远的文字王国，生活着一只勇敢的小黄鸭。\n它听说王国的某个角落藏有无尽的财富与宝藏，这激发了它的冒险精神。\n于是，小黄鸭决定不顾一切，\n踏上寻宝之旅，\n穿越二维世界的迷宫地形，\n寻找传说中的这一路惊险又刺激，\n你准备好了吗？\n");
    printf("\n\n") ;
    printf("请输入选项对应的编号进行选择：\na:开始第一关\nb:开始第二关\nc:开始第三关\nq:退出\n");
    while(1){
        ch=getch();
        if(ch=='q') {
            printf("已退出！请按任意键关闭窗口");
            exit(0);
        }
        else if(ch=='a'){  
            // 加载第一关地图
            if(LoadMapFromFile("平凡之路.map") == 0) {
                printf("无法加载地图文件：平凡之路.map\n");
                exit(1);
            }
            break;
        }
        else if(ch=='b'){  
            // 加载第二关地图
            if(LoadMapFromFile("康庄大道.map") == 0) {
                printf("无法加载地图文件：康庄大道.map\n");
                exit(1);
            }
            break;
        }
        else if(ch=='c'){  
            // 加载第三关地图
            if(LoadMapFromFile("魔王之旅.map") == 0) {
                printf("无法加载地图文件：魔王之旅.map\n");
                exit(1);
            }
            break;
        }
        else continue;
    } 
}

//模式选择函数
int Choice(){
    char c;
    system("cls"); // 清屏（Windows系统）
    printf("\n请选择游戏模式：\n");
    printf("a:实时输入模式\n");
    printf("b:编程模式\n");
    printf("c:返回上一级\n");
    
    while(1){
        c = getch();
        if(c == 'c'){
            system("cls");
            Welcome();
        }
        else if(c == 'a' || c == 'b'){
            return c;
        }
        else {
            printf("输入无效，请重新选择(a/b/c): ");
        }
    }
}

// 从文件加载地图函数
int LoadMapFromFile(const char *filename) {
    FILE *fp;
    char line[100];
    int row = 0, col = 0;
    int max_cols = 0;
    int treasure_count = 0;  // 统计宝藏数量
    
    // 尝试从当前目录的.map文件夹中读取文件
    char filepath[256];
    sprintf(filepath, ".map/%s", filename);
    
    fp = fopen(filepath, "r");
    if(fp == NULL) {
        // 如果找不到，尝试直接在当前目录查找
        fp = fopen(filename, "r");
        if(fp == NULL) {
            return 0;  // 文件打开失败
        }
    }
    
    // 清空地图
    memset(map, 0, sizeof(map));
    
    // 读取地图数据
    while(fgets(line, sizeof(line), fp) != NULL && row < 21) {
        // 移除行尾的换行符
        line[strcspn(line, "\r\n")] = 0;
        
        col = 0;
        // 读取当前行的字符
        while(line[col] != '\0' && col < 21) {
            map[row][col] = line[col];
            
            // 统计宝藏数量
            if(line[col] == 'T') {
                treasure_count++;
            }
            
            col++;
        }
        
        if(col > max_cols) {
            max_cols = col;
        }
        
        row++;
    }
    
    fclose(fp);
    
    // 设置地图的实际尺寸
    map_rows = row;
    map_cols = max_cols;
    
    // 设置全局变量treasures的值
    treasures = treasure_count;
    
    // 重置小黄鸭的起始位置（可以根据需要修改，这里保持原逻辑(1,1)）
    x = 1;
    y = 1;
    count = 0;  // 重置找到的宝藏数量
    energy_lose = 0;  // 重置消耗体力
    step = 0;  // 重置步数
    
    printf("地图加载成功！宝藏数量：%d\n", treasures);
    
    return 1;  // 加载成功
}

// 编程模式执行函数
void ProgramMode(char *program) {
    int i;
    int length = strlen(program);
    
    for(i = 0; i < length && count < treasures; i++) {
        char direction;
        
        // 将U/D/L/R转换为对应的方向键
        switch(program[i]) {
            case 'U': case 'u': direction = 'W'; break;
            case 'D': case 'd': direction = 'S'; break;
            case 'L': case 'l': direction = 'A'; break;
            case 'R': case 'r': direction = 'D'; break;
            default: continue; // 跳过无效字符
        }
        
        Move(&x, &y, direction);
        Update(x, y);
        
        Sleep(300); // Windows下的延迟
    }
}

//获取地图上的位置(用于后续调用判断当前位置是什么)
char GetMap(int a, int b){
    if(a >= 0 && a < map_rows && b >= 0 && b < map_cols){
        return map[a][b];
    }
    return 'W';
} 

// 绘制地图函数 
void DrawMap(int a, int b) {
    char tempMap[21][21];
    int i,j;
    
    // 复制地图
    for(i = 0; i < map_rows; i++) {
        for(j = 0; j < map_cols; j++) {
            tempMap[i][j] = map[i][j];
        }
    }
    
    // 在当前位置放置小黄鸭
    if(a >= 0 && a < map_rows && b >= 0 && b < map_cols) {
        tempMap[a][b] = 'Y';
    }
    
    // 输出地图
    for(i = 0; i < map_rows; i++) {
        for(j = 0; j < map_cols; j++) {
            printf("%2c", tempMap[i][j]);
        }
        printf("\n");
    }
}

// 小黄鸭移动函数
void Move(int *x, int *y, char direction) {
    int newX = *x, newY = *y;
    char t=' ';
    
    // 根据输入计算新位置  已处理大小写问题 
    switch(direction) {
        case 'D': case 'd': newY++; t='R'; break;
        case 'A': case 'a': newY--; t='L'; break;
        case 'W': case 'w': newX--; t='U'; break;
        case 'S': case 's': newX++; t='D'; break;
        default: return; // 无效输入
    }
    
    //只要走一步，就一定先消耗一份能量
    energy_lose++;  
    
    // 发现宝藏 
    if(GetMap(newX, newY) == 'T'){
        map[newX][newY] = ' ';  /*取走宝藏*/ 
        count++;
    } 
    
    //走入陷阱 
    if(GetMap(newX, newY) == 'D'){
        energy_lose++; /*走入陷阱，另外消耗一份能量*/
    } 
    
    // 不能穿墙 
    if(GetMap(newX, newY) != 'W') {
        *x = newX;
        *y = newY;
    }
    
    allstep[step] = t;
    step++;
}

// 更新渲染地图函数 
void Update(int x, int y) {
    system("cls"); // 清屏（Windows系统）
    printf("\n\n") ;
    DrawMap(x, y);
    printf("体力消耗：%d\n控制方法：按W向上移动，按S向下移动，按A向左移动，按D向右移动，按I原地不动，按Q结束冒险\n", energy_lose);
    printf("宝藏：已找到 %d / 总共 %d\n", count, treasures);  // 显示宝藏进度
}

//实时输入函数
int Input() {
    char ch;
    ch = getch();
    return ch;
}
