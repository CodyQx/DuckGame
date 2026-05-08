#include <stdio.h>
#include "head.h"
//主函数 
int main() {
    char direction;
    char mode; 
    Welcome();
    
    //模式选择
    mode = Choice();
     
    // 初始显示地图
    Update(x, y);
    
    // 游戏循环
    if(mode == 'a'){
    //实时输入模式 
        while(count<treasures) {
            direction = Input();  /*调用自定义Input函数获得输入的字符*/
            if(direction == 'Q' || direction == 'q') { // 按Q退出
                break;
            }
            Move(&x, &y,direction);
            Update(x, y);
        }
    }
    else if(mode == 'b'){
        //编程模式
        char program[500];
        printf("请输入移动指令移动小黄鸭，按Enter结束输入！\n左：L\n右：R\n上：U\n下：D\n");
        scanf("%s",program);
        ProgramMode(program); 
        if(count<treasures){
            printf("挑战失败！！！结束请按Q\n");
            char x = getch();
            
            if(x == 'Q' || x=='q') exit(0);
        } 
    } 
    system("cls"); // 清屏（Windows系统）

    printf("\n\n\n\n\n********恭喜你！********\n\n已经找到了所有的宝藏啦~\n");
    printf("行动路径：");
    int i;
    for(i=0;i<=step;i++) printf("%c",allstep[i]);
    
    printf("\n消耗的体力为：%d\n找到的宝藏数量：%d\n",energy_lose,treasures) ;
    
    getch(); // 等待用户按任意键，防止exe文件执行完毕后闪退 

    
    return 0;
}


