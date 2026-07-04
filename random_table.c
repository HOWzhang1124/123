#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <string.h>
#include <windows.h>
//严浩彰，陈文迪，韦立和
void enableColor()//颜色
{
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD dwMode = 0;
    GetConsoleMode(hOut, &dwMode);
    dwMode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
    SetConsoleMode(hOut, dwMode);
}
// 链表结构，用来存每局游戏的记录
struct GameRecord {
    int round;
    int difficulty;
    int maxAttempts;
    int usedAttempts;
    int target;
    int won;
    struct GameRecord *next;
};
typedef struct GameRecord GameRecord;

//
GameRecord *createNode(int r,int d,int maxA,int usedA,int t,int w)
{
    GameRecord*p = (GameRecord*)malloc(sizeof(GameRecord));
    if (p==NULL) {
        printf("内存不够了！\n");
        return NULL;
    }
    p->round=r;
    p->difficulty=d;
    p->maxAttempts=maxA;
    p->usedAttempts=usedA;
    p->target=t;
    p->won=w;
    p->next=NULL;
    return p;
}
//定义困难模式的rgb颜色值不超过255
int clamp(int val)
{
    if(val<0) return 0;
    if(val>255) return 255;
    return val;
}
// 往链表末尾加一条记录
GameRecord *addRecord(GameRecord *head,int r,int d,int maxA,int usedA,int t,int w)
{
    GameRecord *newNode=createNode(r,d,maxA,usedA,t,w);
    if (newNode==NULL) return head;

    if (head==NULL) {
        return newNode;
    }
    // 找到最后一个节点
    GameRecord *cur=head;
    while (cur->next!=NULL){
        cur=cur->next;
    }
    cur->next=newNode;
    return head;
}

// 输出所有历史记录
void showHistory(GameRecord *head)
{
    GameRecord *p;
    if (head==NULL){
        printf("\n还没有游戏记录哦！\n");
        return;
    }

    printf("\n========== 游戏历史记录 ==========\n");
    printf("局数  难度    最大次数  使用次数  答案    结果\n");
    printf("---------------------------------------------\n");

    p=head;
    while (p!=NULL){
        char diff[10];
        if (p->difficulty==1)strcpy(diff, "简单");
        else if(p->difficulty==2)strcpy(diff, "中等");
        else if(p->difficulty==3)strcpy(diff, "困难");
        else strcpy(diff, "未知");

        printf(" %2d   %s     %2d        %2d      %4d    %s\n",
               p->round, diff, p->maxAttempts, p->usedAttempts,
               p->target, p->won ? "赢了" : "输了");
        p=p->next;
    }
    printf("=============================================\n");
}

// 统计胜率
void showStats(GameRecord *head)
{
    GameRecord *p;
    int total=0,win=0;
    int easy_t=0,easy_w=0;
    int mid_t=0,mid_w=0;
    int hard_t=0,hard_w=0;

    if(head==NULL)return;

    p = head;
    while (p!=NULL){
        total++;
        if(p->won)win++;

        if(p->difficulty==1){
            easy_t++;
            if(p->won)easy_w++;
        }else if(p->difficulty==2){
            mid_t++;
            if(p->won)mid_w++;
        } else if(p->difficulty==3){
            hard_t++;
            if(p->won)hard_w++;
        }
        p=p->next;
    }

    printf("\n--- 统计 ---\n");
    printf("总局数: %d  赢了: %d  胜率: %.1f%%\n",total,win,100.0*win/total);
    if (easy_t > 0)
        printf("简单: %d局 赢了%d局 胜率%.1f%%\n",easy_t,easy_w,100.0*easy_w/easy_t);
    if (mid_t > 0)
        printf("中等: %d局 赢了%d局 胜率%.1f%%\n",mid_t,mid_w,100.0*mid_w/mid_t);
    if (hard_t > 0)
        printf("困难: %d局 赢了%d局 胜率%.1f%%\n",hard_t,hard_w,100.0*hard_w/hard_t);
}

// 释放链表内存
void deleteList(GameRecord *head)
{
    GameRecord *tmp;
    while (head!=NULL){
        tmp=head;
        head=head->next;
        free(tmp);
    }
}

// 游戏逻辑
//困难难度部分
int get_random(void)
{
    return rand()%1001;
}
int   compa(int a,int b)
{
    int diff=abs(a-b);
    if (a==b) {
        printf("恭喜你，猜对了！\n");
        return 1;
    }
    if (a>b)
    {
    if (diff<=10)
        printf("\n\033[38;2;%d;%d;0m%d\033[0m\n数字相差在10以内了,加油!\n",clamp(diff),clamp(255-a+b),a);//提示
    else if(diff<=255)
        printf("\n\033[38;2;%d;%d;0m%d\033[0m\n",clamp(diff),clamp(255-a+b),a);
    else
        printf("\n\033[38;2;%d;%d;0m%d\033[0m\n",clamp(diff),clamp(255-a+b),a);
    return 0;
    }
    else
    {
     if (diff<=10)
        printf("\n\033[38;2;0;%d;%dm%d\033[0m\n数字相差在10以内了,加油!\n",clamp(255-b+a),clamp(diff),a);//提示
    else if(diff<=255)
        printf("\n\033[38;2;0;%d;%dm%d\033[0m\n",clamp(255-b+a),clamp(diff),a);
    else
        printf("\n\033[38;2;0;%d;%dm%d\033[0m\n",clamp(255-b+a),clamp(diff),a);
    return 0;
    }
}
//中等难度部分
int compar(int a,int b,int c)
{
    static int min=0;
    static int max=1000;
    if(c==0){
        min=0;
        max=1000;
    }
    int diff=abs(a-b);

    // 检查是否在有效区间内
    if (a<=min||a>=max){
        printf("这个数已经在区间(%d,%d)外了，重新猜一个吧！\n",min,max);
        return 0;
    }

    if (a==b) {
        printf("恭喜你，猜对了！\n");
        return 1;
    }
    if (diff<=10)
        printf("\n");
    else if (diff<=50)
        printf("接近了！\n");//提示
    else if (diff<=100)
        printf("有点远\n");
    else if (diff<=200)
        printf("很远\n");
    else
        printf("差得非常远！\n");

    if (a<b) {
        min=a;
        printf("猜小了,现在区间在(%d,%d)\n",min,max);
    } else {
        max=a;
        printf("猜大了,现在区间在(%d,%d)\n",min,max);
    }
    return 0;
}
//简单难度部分
int compare(int a,int b)
{
    int diff=abs(a-b);
    if (a==b) {
        printf("恭喜你，猜对了！\n");
        return 1;
    }
    if (diff<=10)
        printf("非常接近了！\n");//提示
    else if (diff<=50)
        printf("接近了！\n");
    else if (diff<=100)
        printf("有点远\n");
    else if (diff<=200)
        printf("很远\n");
    else
        printf("差得非常远！\n");

    if (a<b)
        printf("猜小了\n");
    else
        printf("猜大了\n");
    return 0;
}
//严浩彰，陈文迪，韦立和
// 主函数
int main(void)
{
    enableColor();  // 颜色
    system("chcp 65001 > nul");  
    srand((unsigned)time(NULL));  // 初始化随机数

    GameRecord *history=NULL;  // 链表头指针
    int round=0;               // 局数计数

    printf("#######！！！欢迎进入猜数游戏！！！######\n");

    // 菜单
    for (;;) {
        printf("\n        ###选择难度###\n");
        printf("        1. 简单 20次数\n");
        printf("        2. 中等 10次数\n");
        printf("        3. 困难 8次数\n");
        printf("        4. 查看历史记录\n");
        printf("        0. 退出游戏\n");
        int choice;
        printf("请输入选择: ");//首页
        if (scanf("%d", &choice)!=1) {
            int ch;
            while ((ch=getchar())!='\n'&&ch!= EOF);  // 清空输入缓冲区
            if (ch==EOF) break;  // 输入错误，结束，退出
            printf("请输入数字！\n");
            continue;
        }

        if (choice==0){  // 退出游戏
            printf("\n退出游戏，感谢游玩！\n");
            break;
        }

        if (choice==4){  // 查看历史记录
            showHistory(history);
            showStats(history);
            continue;
        }

        int m;
        switch (choice){
            case 1:m=20; break;
            case 2:m=10; break;
            case 3:m=8;  break;
            default:
                printf("错误！请重新选择。\n");
                continue;
        }//根据输入的数字给不同模式可猜次数

        int n=get_random();
        int won=0;
        int used=0;

        printf("目标数字已生成(0~1000)，开始猜！\n");
        if (m==8){
            printf("困难模式玩法,数字颜色偏红代表偏大,数字颜色偏蓝代表偏小,数字越接近绿色代表越接近正确数字");
            for (int i=0;i<m;i++){
                printf("\n输入你猜的数字(剩余%d次):",m-i);
                int p;
                if(scanf("%d",&p)!=1){
                    int ch;
                    while ((ch=getchar())!='\n'&&ch!=EOF);  // 清空非法输入
                    if(ch==EOF)break;  // 输入结束
                    i--;
                    continue;
                }
                used++;
                if (compa(p,n)){
                    won=1;
                    break;
                }
            }
        //中等难度
        }else if(m==10){
            for (int i=0;i<m;i++) {
                printf("输入你猜的数字（剩余%d次): ",m-i);
                int p;
                if(scanf("%d",&p)!=1){
                    int ch;
                    while((ch=getchar())!='\n'&&ch!=EOF);  // 清空非法输入
                    if(ch==EOF) break;  // 输入结束
                    i--;
                    continue;
                }
                used++;
                if(compar(p,n,i)){
                    won=1;
                    break;
                }
            }
        //简单难度
        else {
            for (int i=0;i<m;i++){
                printf("输入你猜的数字（剩余%d次):",m-i);
                int p;
                if(scanf("%d",&p)!=1){
                    int ch;
                    while ((ch=getchar())!='\n'&&ch!=EOF);  // 清空非法输入
                    if(ch==EOF)break;  // 输入结束
                    i--;
                    continue;
                }
                used++;
                if (compare(p,n)){
                    won=1;
                    break;
                }
            }
        }

        printf("游戏结束！答案是 %d\n",n);

        // 把本局结果存入链表
        round++;
        history=addRecord(history,round,choice,m,used,n,won);
    }

    // 退出
    if(history!=NULL) {
        showHistory(history);
        showStats(history);
    }

    deleteList(history);
    return 0;
}//严浩彰，陈文迪，韦立和