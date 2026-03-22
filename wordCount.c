#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// 统计字符数
int countChar(FILE *fp) {
    int count = 0;
    char ch;
    while ((ch = fgetc(fp)) != EOF) { // 逐字符读取，直到文件结束
        count++;
    }
    rewind(fp); // 文件指针回到开头
    return count;
}

// 统计单词数（空格、逗号分割）
int countWord(FILE *fp) {
    int count = 0;
    char line[1024];
    char *token;
    const char *delim = " ,"; // 分隔符：空格、逗号
    while (fgets(line, 1024, fp) != NULL) { // 逐行读取
        token = strtok(line, delim); // 分割字符串
        while (token != NULL) {
            count++;
            token = strtok(NULL, delim);
        }
    }
    rewind(fp);
    return count;
}

int main(int argc, char *argv[]) {
    // 校验参数个数
    if (argc != 3) {
        printf("参数错误！使用格式：wordCount.exe -c/-w 文件名.txt\n");
        return 1;
    }
    // 打开文件
    FILE *fp = fopen(argv[2], "r");
    if (fp == NULL) {
        printf("文件不存在或打开失败！\n");
        return 1;
    }
    // 执行统计
    if (strcmp(argv[1], "-c") == 0) {
        int c = countChar(fp);
        printf("字符数：%d\n", c);
    } else if (strcmp(argv[1], "-w") == 0) {
        int w = countWord(fp);
        printf("单词数：%d\n", w);
    } else {
        printf("参数错误！仅支持-c（统计字符）和-w（统计单词）\n");
        fclose(fp);
        return 1;
    }
    // 关闭文件
    fclose(fp);
    return 0;
}
