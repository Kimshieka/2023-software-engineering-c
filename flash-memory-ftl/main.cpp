#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include "head.h"

int main() {

    int style; // 1 : 정적 섹터
               // 2 : 정적 블록
               // 3 : 동적 섹터
               // 4 : 동적 블록
    int megabyte;
    int line;
    int valid;
    char ch;

    char temp = 'A';

    printf("플래시메모리의 크기를 입력(MegaByte): ");
    scanf_s("%d", &megabyte);

    printf("\n매핑 방식을 선택 :\n");
    printf("정적 섹터 매핑 : 1\n정적 블록 매핑 : 2\n동적 섹터 매핑 : 3\n동적 블록 매핑 : 4\n ");
    scanf_s("%d", &style);
    
    init(megabyte);
    Stable(megabyte, style);

    Print_table(megabyte, style);


    FTL_write(style, 2, temp);
    FTL_write(style, 2, temp);
    FTL_write(style, 2, temp);
    FTL_write(style, 2, temp);
    FTL_write(style, 2, temp);
    FTL_write(style, 2, temp);

    Print_table(megabyte, style);
    return 0;

}